/*
 * MainMenuState.h
 *
 * Main menu: start or leave.
 */

#ifndef GAME_MAINMENUSTATE_H_
#define GAME_MAINMENUSTATE_H_

#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include <glm/glm.hpp>
#include <glm/gtx/compatibility.hpp>

#include "../engine/AudioSource.h"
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
#include "PrologueState.h"

class MainMenuState : public State {
	std::vector<GLuint> texturesID;
	std::vector<GLuint> textureStart;
	std::vector<GLuint> textureExit;
	std::vector<GLuint> textureIcone;

	std::vector<GUITexture> guiMenu;
	GUIRenderer guirenderer = GUIRenderer();

	float time = 0;
	float time2 = 0;
	int contador = 0;
	int contadorText = 0;
	float frames = 1;

	int op = 0;
	int opMax = 2;

	bool inputLocked = false;

	float timeStartButton = 0;
	int contadorFrameStartButton = 0;
	int contadorFrameExitButton = 0;
	int contadorIcone = 0;

	float timeIcone = 0;

	bool startButton = true;

	float timeFadeout = 0;

	int c = 0;

	std::unique_ptr<AudioSource> fireSource, cicadaSource, forestSource;

public:
	MainMenuState();

	~MainMenuState() = default;

	void Update(float dt) override;

	void Render() override;
};

#endif /* GAME_MAINMENUSTATE_H_ */
