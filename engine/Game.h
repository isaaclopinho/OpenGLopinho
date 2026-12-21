/*
 * Game.h
 *
 * Window, OpenGL context and main loop. Runs the current State and handles state
 * changes and the loading screen.
 */

#ifndef GAME_H_
#define GAME_H_

#include <functional>
#include <memory>
#include <stack>
#include <string>

#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include <GL/glew.h>

#include "AudioSystem.h"
#include "State.h"

class Game {
private:
	float dt;
	Uint64 frameStart; // high-resolution counter at the start of the frame
	double counterFrequency; // counter ticks per second
	SDL_GLContext context;
	std::function<State*()> nextState; // builds the state that replaces the current one
	std::stack<State*> states;
	static Game* instance;
	void CalculateDeltaTime();
	void ApplyStateChange();
	void LimitFrameRate();
	void DeleteStates();

	bool quitRequested = false;
	bool vsync = false; // the driver syncs SwapWindow to the display
	bool devMode = false; // debug keys (kill all, lose HP, ...)

	// loading screen
	bool loading = false;
	int loadingSteps = 0;
	Uint64 lastLoadingDraw = 0;
	void DrawLoadingScreen();
	std::function<void(float)> loadingScreen;

public:
	int width, height;
	float constant = 1;
	// Freezes game time for a moment (impact feedback when an attack connects)
	void HitStop(float seconds);
	Uint64 hitStopUntil = 0; // high-resolution counter value
	SDL_Window* window;
	SDL_Renderer* renderer;
	Game(std::string nome, int w, int h, bool devMode = false);
	float GetAspectRatio();
	~Game();
	// Runs the main loop until the window closes or no state is left (takes ownership of
	// first); every state is deleted when it returns
	void Run(State* first);
	SDL_GLContext GetContext();
	// Replaces the current state at the end of the frame: the old one is deleted first, then
	// make() builds the new one, so two states never share singletons (player, renderer)
	void AddState(std::function<State*()> make);
	State* GetState();
	static Game* GetInstance();
	float GetDeltaTime();

	void RequestQuit() { quitRequested = true; }
	bool IsDevMode() const { return devMode; }

	// Loading screen while a state builds itself (call from its constructor);
	// LoadingProgress is called by the loader for every asset it loads
	void BeginLoading();
	void LoadingProgress();
	void EndLoading();
	// Draws the loading screen on the default framebuffer (progress: 0 to 1); the engine
	// clears the screen before and presents it after
	void SetLoadingScreen(std::function<void(float progress)> draw) { loadingScreen = std::move(draw); }
};

#endif /* GAME_H_ */
