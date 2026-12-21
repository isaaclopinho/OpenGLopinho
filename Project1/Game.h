#pragma once
#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include <string>
#include <stack>
#include <memory>
#include "State.h"
#include "AudioSystem.h"
#include <GL/glew.h>

class GUIRenderer;

class Game
{
private:
	float dt;
	Uint64 frameStart;          // high-resolution counter at the start of the frame
	double counterFrequency;    // counter ticks per second
	SDL_GLContext context;
	State* newState;
	std::stack<State*> states;
	static Game* instance;
	void CalculateDeltaTime();
	void ApplyStateChange();
	void LimitFrameRate();

	bool quitRequested = false;
	bool vsync = false;         // the driver syncs SwapWindow to the display
	bool devMode = false;       // debug keys (kill all, lose HP, ...)

	// pause menu
	bool paused = false;
	int pauseOption = 0;        // 0: continue, 1: back to the menu
	void UpdatePause();
	void DrawPauseMenu();

	// loading screen
	bool loading = false;
	int loadingSteps = 0;
	Uint64 lastLoadingDraw = 0;
	void DrawLoadingScreen();

	std::unique_ptr<GUIRenderer> overlayRenderer; // pause menu / loading screen
	GLuint overlayDim = 0;      // 1x1 translucent black texture

public:
	int WIDTH, HEIGHT;
	float constant = 1;
	// Freezes game time for a moment (impact feedback when an attack connects)
	void HitStop(float seconds);
	Uint64 hitStopUntil = 0;    // high-resolution counter value
	SDL_Window * window;
	SDL_Renderer* renderer;
	Game(std::string nome, int w, int h, bool devMode = false);
	float GetAspectRatio();
	~Game();
	// startAt: "" (intro video), "menu", "level" or "boss"
	void Run(const std::string& startAt = "");
	SDL_GLContext GetContext();
	// Replaces the current state at the end of the frame (the old one is deleted)
	void AddState(State* toAdd);
	State* GetState();
	static Game* GetInstance();
	float GetDeltaTime();

	void RequestQuit() { quitRequested = true; }
	void ReturnToMenu(); // replaces the current state with the main menu
	bool IsDevMode() const { return devMode; }
	bool IsPaused() const { return paused; }

	// Loading screen while a state builds itself (call from its constructor);
	// LoadingProgress is called by the loader for every asset it loads
	void BeginLoading();
	void LoadingProgress();
	void EndLoading();
};
