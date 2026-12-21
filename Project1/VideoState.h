#pragma once
#pragma once
#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include <glm/glm.hpp>
#include "Game.h"
#include "State.h"
#include "GameCamera.h"
#include "Loader.h"
#include "MasterRenderer.h"
#include "GUITexture.h"
#include "GUIRenderer.h"
#include "Mesh.h"
#include "Movie.h"
#include "GameObject.h"
#include "Renderer.h"
#include "Light.h"
#include "InputManager.h"
#include "ParticleSystem.h"
#include "GameSrc/LevelState.h"

class VideoState : public State {


public:
	VideoState() = default;

	~VideoState() = default;

	void Update(float dt) override {		
		Movie::playfile("res/videos/inicio.ogv", Game::GetInstance()->window, Game::GetInstance()->renderer);
		InputManager::GetInstance().ResetState();
		Game::GetInstance()->AddState(new LevelState());
	};

	void Render() override {
		glClearColor(0, 0, 0, 1.0);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	};
};
