/*
 * IntroState.h
 *
 * Plays the intro video, then opens the main menu.
 */

#ifndef GAME_INTROSTATE_H_
#define GAME_INTROSTATE_H_

#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include <glm/glm.hpp>

#include "../engine/Game.h"
#include "../engine/GameObject.h"
#include "../engine/GUIRenderer.h"
#include "../engine/GUITexture.h"
#include "../engine/InputManager.h"
#include "../engine/Light.h"
#include "../engine/Loader.h"
#include "../engine/MasterRenderer.h"
#include "../engine/Mesh.h"
#include "../engine/ParticleSystem.h"
#include "../engine/Renderer.h"
#include "../engine/State.h"
#include "../engine/VideoPlayer.h"
#include "LevelState.h"
#include "MainMenuState.h"

class IntroState : public State {
public:
	IntroState() = default;

	~IntroState() = default;

	void Update(float dt) override;

	void Render() override;
};

#endif /* GAME_INTROSTATE_H_ */
