#pragma once
#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include <string>
#include <stack>
#include "State.h"
#include "AudioSystem.h"
#include <GL/glew.h>


class Game
{
private:
	float dt;
	int frameStart;
	SDL_GLContext context;	
	const int FPS = 30;

	//aiLogStream logStream;
	State* newState;
	std::stack<State*> states;
	static Game* instance;
	void CalculateDeltaTime();

public:
	int WIDTH, HEIGHT;

	float constant = 1;

	SDL_Window * window;
	SDL_Renderer* renderer;
			
	Game(std::string nome, int w, int h);
	float GetAspectRatio();
	~Game();
	// startAt: "" (intro video), "menu", "level" or "boss"
	void Run(const std::string& startAt = "");
	SDL_GLContext GetContext();
	void AddState(State* toAdd);
	State* GetState();
	static Game* GetInstance();
	float GetDeltaTime();
};

