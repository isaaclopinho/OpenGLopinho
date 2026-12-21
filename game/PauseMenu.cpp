/*
 * PauseMenu.cpp
 *
 * Author: Isaac
 */

#include "PauseMenu.h"

#include <vector>

#include "../engine/Game.h"
#include "../engine/GUIRenderer.h"
#include "../engine/GUITexture.h"
#include "../engine/InputManager.h"
#include "../engine/Loader.h"
#include "MainMenuState.h"

PauseMenu::PauseMenu() = default;

PauseMenu::~PauseMenu() {
	if (dimTexture) {
		glDeleteTextures(1, &dimTexture);
	}
}

bool PauseMenu::Update() {
	InputManager& in = InputManager::GetInstance();
	const bool toggle = in.KeyPress(SDLK_ESCAPE) || in.ControllerButtonPress(X360_START);

	if (!open) {
		if (toggle || in.FocusLost()) {
			open = true;
			option = Option::CONTINUE;
			SDL_SetRelativeMouseMode(SDL_FALSE);
		}
		return open;
	}

	if (in.KeyPress(SDLK_UP) || in.KeyPress(SDLK_w) || in.ControllerButtonPress(X360_DPADUP)) {
		option = Option::CONTINUE;
	}
	if (in.KeyPress(SDLK_DOWN) || in.KeyPress(SDLK_s) || in.ControllerButtonPress(X360_DPADDOWN)) {
		option = Option::BACK_TO_MENU;
	}

	const bool confirm = in.KeyPress(SDLK_SPACE) || in.KeyPress(SDLK_RETURN) || in.ControllerButtonPress(X360_A);
	if (toggle || (confirm && option == Option::CONTINUE)) {
		open = false;
		SDL_SetRelativeMouseMode(SDL_TRUE);
		in.ResetState(); // the key that closed the menu must not act in the game
	} else if (confirm && option == Option::BACK_TO_MENU) {
		Game::GetInstance()->AddState([] { return new MainMenuState(); });
	}
	return true;
}

void PauseMenu::Render() {
	if (!open) {
		return;
	}
	if (!renderer) {
		renderer = std::make_unique<GUIRenderer>();
	}
	if (!dimTexture) {
		const unsigned char dim[4] = {0, 0, 0, 170};
		glGenTextures(1, &dimTexture);
		glBindTexture(GL_TEXTURE_2D, dimTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, dim);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	}

	// the main menu's buttons: frame 12 is the highlighted look
	const bool onContinue = option == Option::CONTINUE;
	const GLuint start = Loader::LoadTexture(onContinue ? "img/menu/start_button/frame_12.png" : "img/menu/start_button/frame_1.png");
	const GLuint leave = Loader::LoadTexture(onContinue ? "img/menu/exit_button/frame_1.png" : "img/menu/exit_button/frame_12.png");

	const Game* game = Game::GetInstance();
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, game->width, game->height);

	std::vector<GUITexture> guis;
	guis.emplace_back(dimTexture, glm::vec2(0, 0), glm::vec2(1, 1));
	guis.emplace_back(start, glm::vec2(0, 0.12f), glm::vec2(125.0f / 1280.0f, 88.0f / 720.0f) * 1.4f);
	guis.emplace_back(leave, glm::vec2(0, -0.22f), glm::vec2(93.0f / 1280.0f, 83.0f / 720.0f) * 1.4f);
	renderer->Render(guis);
}
