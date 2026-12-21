/*
 * Game.cpp
 */

#include "Game.h"

#include <cmath>
#include <stdexcept>

#include <assimp/cimport.h>

#include "InputManager.h"

Game* Game::instance = nullptr;

namespace {
// Shows the error and aborts the start-up (caught in main)
[[noreturn]] void Fatal(const std::string& what, const std::string& detail) {
	const std::string message = what + "\n\n" + detail;
	fprintf(stderr, "%s\n", message.c_str());
	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Shogun", message.c_str(), nullptr);
	throw std::runtime_error(message);
}

#ifndef NDEBUG
void GLAPIENTRY OnGLDebugMessage(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei, const GLchar* message, const void*) {
	if (severity == GL_DEBUG_SEVERITY_NOTIFICATION || severity == GL_DEBUG_SEVERITY_LOW) {
		return; // drivers report lots of harmless notes (buffer placement, ...)
	}
	fprintf(stderr, "[OpenGL %s] %s\n", severity == GL_DEBUG_SEVERITY_HIGH ? "error" : "warning", message);
}
#endif
} // namespace

Game::Game(std::string title, int width, int height, bool devMode)
	: dt(0), width(width), height(height), devMode(devMode) {
	if (instance == nullptr) {
		instance = this;
	}

	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER) != 0) {
		Fatal("Could not start SDL.", SDL_GetError());
	}

	counterFrequency = (double)SDL_GetPerformanceFrequency();
	frameStart = SDL_GetPerformanceCounter();

	if ((window = SDL_CreateWindow(title.data(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_OPENGL)) == nullptr) {
		Fatal("Could not create the window.", SDL_GetError());
	}

	// The videos are drawn with this SDL renderer on the same window the game draws on
	// with OpenGL. Windows' default (Direct3D) stops showing once OpenGL has presented
	// a frame on some GPUs (the video after the menu froze on NVIDIA), so use OpenGL.
	SDL_SetHint(SDL_HINT_RENDER_DRIVER, "opengl");
	if ((renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED)) == nullptr) {
		Fatal("Could not create the video renderer.", SDL_GetError());
	}

	// OpenGL 3.3 core profile, double buffered
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
#ifndef NDEBUG
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
#endif

	if ((context = SDL_GL_CreateContext(window)) == nullptr) {
		Fatal("Could not create an OpenGL 3.3 context.\nUpdate the graphics driver.", SDL_GetError());
	}

	// vsync: adaptive if the driver has it (no stutter when a frame is late), else regular
	vsync = SDL_GL_SetSwapInterval(-1) == 0 || SDL_GL_SetSwapInterval(1) == 0;

	glewExperimental = GL_TRUE;
	const GLenum glewResult = glewInit();
	if (glewResult != GLEW_OK) {
		Fatal("Could not load the OpenGL functions.", (const char*)glewGetErrorString(glewResult));
	}

	std::cout << "OpenGL: " << glGetString(GL_VERSION) << " on " << glGetString(GL_RENDERER)
			  << (vsync ? " (vsync)" : " (no vsync)") << std::endl;

#ifndef NDEBUG
	if (GLEW_KHR_debug) {
		glEnable(GL_DEBUG_OUTPUT);
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
		glDebugMessageCallback(OnGLDebugMessage, nullptr);
	}
#endif

	// (GL_POLYGON_SMOOTH / GL_LINE_SMOOTH were enabled here: legacy anti-aliasing that can
	// draw seams with blending; the scene already uses 8x MSAA)
	glEnable(GL_MULTISAMPLE);

	AudioSystem::Instance().Init();
}

float Game::GetAspectRatio() {
	return (float)width / (float)height;
}

Game::~Game() {
	// states first: they release OpenGL and OpenAL objects
	DeleteStates();

	AudioSystem::Instance().Shutdown();
	aiDetachAllLogStreams();
	SDL_DestroyRenderer(renderer);
	SDL_GL_DeleteContext(context);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

SDL_GLContext Game::GetContext() {
	return context;
}

void Game::AddState(std::function<State*()> make) {
	if (nextState) { // already changing state this frame: keep the first request
		return;
	}
	nextState = std::move(make);
}

State* Game::GetState() {
	return states.empty() ? nullptr : states.top();
}

Game* Game::GetInstance() {
	return instance;
}

void Game::ApplyStateChange() {
	if (nextState) {
		// states only ever move forward (video -> menu -> level -> boss): the old one goes
		// before the new one is built
		std::function<State*()> make = std::move(nextState);
		nextState = nullptr;
		if (!states.empty()) {
			delete states.top();
			states.pop();
		}
		states.push(make());
	} else if (!states.empty() && states.top()->ShouldRemove()) {
		delete states.top();
		states.pop();
	}
}

void Game::Run(State* first) {
	states.push(first);

	while (!states.empty() && !quitRequested) {
		CalculateDeltaTime();

		InputManager& input = InputManager::GetInstance();
		input.Update();
		if (input.QuitRequested()) {
			break;
		}

		// F11 / Alt+Enter: fullscreen (the display switches to the game's resolution)
		if (input.KeyPress(SDLK_F11) || (input.KeyPress(SDLK_RETURN) && (SDL_GetModState() & KMOD_ALT))) {
			const bool fullscreen = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;
			SDL_SetWindowFullscreen(window, fullscreen ? 0 : SDL_WINDOW_FULLSCREEN);
		}

		AudioSystem::Instance().Update(dt);
		states.top()->Update(dt);
		states.top()->Render();

		ApplyStateChange();

		SDL_GL_SwapWindow(window);
		LimitFrameRate();
	}
	DeleteStates();
}

void Game::DeleteStates() {
	nextState = nullptr;
	while (!states.empty()) {
		delete states.top();
		states.pop();
	}
}

void Game::LimitFrameRate() {
	if (vsync) {
		return; // SwapWindow already waited for the display
	}
	// no vsync: cap at 120 fps; sleep most of the wait, then spin for precision
	const double target = 1.0 / 120.0;
	const Uint64 end = frameStart + (Uint64)(target * counterFrequency);
	Uint64 now = SDL_GetPerformanceCounter();
	if (now < end) {
		const double remainingMs = (end - now) * 1000.0 / counterFrequency;
		if (remainingMs > 2.0) {
			SDL_Delay((Uint32)(remainingMs - 2.0));
		}
		while (SDL_GetPerformanceCounter() < end) {
		}
	}
}

void Game::CalculateDeltaTime() {
	const Uint64 now = SDL_GetPerformanceCounter();
	dt = (float)((now - frameStart) / counterFrequency);
	dt = std::min(dt, 0.1f); // a long frame (e.g. a level load) must not become one huge physics step
	dt *= constant;
	if (now < hitStopUntil) {
		dt *= 0.05f;
	}
	frameStart = now;
}

void Game::HitStop(float seconds) {
	hitStopUntil = std::max(hitStopUntil, SDL_GetPerformanceCounter() + (Uint64)(seconds * counterFrequency));
}

float Game::GetDeltaTime() {
	return dt;
}

// ---------------------------------------------------------------- loading screen

void Game::BeginLoading() {
	loading = true;
	loadingSteps = 0;
	lastLoadingDraw = 0;
	DrawLoadingScreen();
}

void Game::LoadingProgress() {
	if (!loading) {
		return;
	}
	loadingSteps++;
	SDL_PumpEvents(); // keep the window responsive (Windows flags it as frozen otherwise)
	const Uint64 now = SDL_GetPerformanceCounter();
	if ((now - lastLoadingDraw) / counterFrequency > 1.0 / 30.0) {
		DrawLoadingScreen();
	}
}

void Game::EndLoading() {
	loading = false;
}

void Game::DrawLoadingScreen() {
	static bool drawing = false; // loading the screen's own textures reports progress too
	if (drawing) {
		return;
	}
	drawing = true;
	lastLoadingDraw = SDL_GetPerformanceCounter();

	// this runs in the middle of asset loading (a mesh may be setting up its vertex array):
	// put back every binding it changes, or that setup continues on the wrong objects
	GLint vao, arrayBuffer, program, activeTexture, texture, framebuffer, viewport[4];
	glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &vao);
	glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &arrayBuffer);
	glGetIntegerv(GL_CURRENT_PROGRAM, &program);
	glGetIntegerv(GL_ACTIVE_TEXTURE, &activeTexture);
	glActiveTexture(GL_TEXTURE0);
	glGetIntegerv(GL_TEXTURE_BINDING_2D, &texture);
	glGetIntegerv(GL_FRAMEBUFFER_BINDING, &framebuffer);
	glGetIntegerv(GL_VIEWPORT, viewport);
	const GLboolean depthTest = glIsEnabled(GL_DEPTH_TEST), blend = glIsEnabled(GL_BLEND);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, width, height);
	glClearColor(0, 0, 0, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// the number of assets varies per level: a bar that approaches the end as they load
	if (loadingScreen) {
		loadingScreen(1.0f - std::exp(-loadingSteps / 25.0f));
	}
	SDL_GL_SwapWindow(window);

	glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
	glUseProgram(program);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture);
	glActiveTexture(activeTexture);
	glBindVertexArray(vao);
	glBindBuffer(GL_ARRAY_BUFFER, arrayBuffer);
	if (depthTest) {
		glEnable(GL_DEPTH_TEST);
	} else {
		glDisable(GL_DEPTH_TEST);
	}
	if (blend) {
		glEnable(GL_BLEND);
	} else {
		glDisable(GL_BLEND);
	}
	drawing = false;
}
