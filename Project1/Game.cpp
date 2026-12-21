#include "Game.h"
#include "Debug.h"
#include "GameSrc/LevelState.h"
#include "GameSrc/BossState.h"
#include "TestState.h"
#include "VideoState2.h"

#include "MenuState.h"

#define FRAMETIME 16
Game* Game::instance = nullptr;

Game::Game(std::string title, int width, int height) : dt(0), frameStart(SDL_GetTicks()) , WIDTH(width), HEIGHT(height) {

	newState = nullptr;


	if (instance == nullptr)
		this->instance = this;


	
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER) != 0) {
		//SDL_GetError());
	}

	if ((window = SDL_CreateWindow(title.data(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_OPENGL)) == nullptr) {
		//SDL_GetError());
	}

	// The videos are drawn with this SDL renderer on the same window the game draws on
	// with OpenGL. Windows' default (Direct3D) stops showing once OpenGL has presented
	// a frame on some GPUs (the video after the menu froze on NVIDIA), so use OpenGL.
	SDL_SetHint(SDL_HINT_RENDER_DRIVER, "opengl");
	if ((renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED)) != nullptr) {
		std::cout << SDL_GetError() << std::endl;
	}

	// desabilitando deprecated code
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	// seta versao para 3.2 do opengl
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);

	//dessenha num buffer pra depois desenhar na tela
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

//    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
//    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 8);


	//cria contexto onde vai renderizar as parada
	if ((context = SDL_GL_CreateContext(window)) == nullptr) {
		//SDL_GetError());
	}

	SDL_GL_SetSwapInterval(0);

	/* Inicializa glew*/
	glewExperimental = GL_TRUE;

	if (GLenum res = glewInit() != GLEW_OK) {
		//glewGetErrorString(res));		
	}
	std::cout << "OpenGL: " << glGetString(GL_VERSION) << " on " << glGetString(GL_RENDERER) << std::endl;
	glEnable(GL_MULTISAMPLE);
	//glEnable(GL_FRAMEBUFFER_SRGB);
	glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
	glHint(GL_POLYGON_SMOOTH_HINT, GL_NICEST);

	glEnable(GL_LINE_SMOOTH);
	glEnable(GL_POLYGON_SMOOTH);

	AudioSystem::Instance().Init();
}

float Game::GetAspectRatio() {
	return (float)WIDTH / (float)HEIGHT;
}

Game::~Game() {
	AudioSystem::Instance().Shutdown();
	aiDetachAllLogStreams();
	// Delete our OpengL context
	SDL_GL_DeleteContext(context);
	// Destroy our window
	SDL_DestroyWindow(window);
	// Shutdown SDL 2
	SDL_Quit();
}

SDL_GLContext Game::GetContext() {
	return context;
}

void Game::AddState(State * toAdd)
{
	newState = toAdd;
}

State * Game::GetState()
{
	return states.top();
}

Game* Game::GetInstance() {
	return instance;
}

void Game::Run(const std::string& startAt) {
	if (startAt == "menu")
		states.push(new MenuState());
	else if (startAt == "level")
		states.push(new LevelState());
	else if (startAt == "boss")
		states.push(new BossState());
	else
		states.push(new VideoState2()); // intro video, then the menu



	while (!states.empty() && !InputManager::GetInstance().QuitRequested()) {
		CalculateDeltaTime();

		InputManager::GetInstance().Update();
		AudioSystem::Instance().Update(dt);
		
		states.top()->Update(dt);

		states.top()->Render();


		if (newState != nullptr) {
			states.push(newState);
			newState = nullptr;
		}

		if (states.top()->ShouldRemove()) {
			states.pop();
		}
		
		//Renders GL on SDL window
		SDL_GL_SwapWindow(window);
		
		
		int currentFrameTime = (SDL_GetTicks() - frameStart);
		if (currentFrameTime < FRAMETIME) {
			//double tEspera = (frameTime - dt) * 1000;
			SDL_Delay(FRAMETIME - currentFrameTime);
		}
	}
		

}

void Game::CalculateDeltaTime() {
	dt = (float)(SDL_GetTicks() - frameStart) / 1000;
	dt = std::min(dt, 0.1f); // a long frame (e.g. a level load) must not become one huge physics step
	dt *= constant;
	if (SDL_GetTicks() < hitStopUntil)
		dt *= 0.05f;
	frameStart = SDL_GetTicks();
}

void Game::HitStop(float seconds) {
	hitStopUntil = std::max(hitStopUntil, SDL_GetTicks() + (Uint32)(seconds * 1000));
}

float Game::GetDeltaTime() {
	return dt;
}

