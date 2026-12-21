/*
 * PauseMenu.h
 *
 * Pause menu of the playable states (Esc / Start): continue or go back to the
 * main menu. The state calls Update first in its own Update (and skips the frame
 * while it is open) and Render last in its own Render.
 *
 * Author: Isaac
 */

#ifndef GAME_PAUSEMENU_H_
#define GAME_PAUSEMENU_H_

#include <memory>

#include <GL/glew.h>

class GUIRenderer;

class PauseMenu {
public:
	PauseMenu();
	~PauseMenu();

	PauseMenu(const PauseMenu&) = delete;
	PauseMenu& operator=(const PauseMenu&) = delete;

	// Handles the menu input; returns true while the game is paused
	bool Update();
	void Render();

	bool IsOpen() const { return open; }

private:
	enum class Option { CONTINUE,
		BACK_TO_MENU };

	bool open = false;
	Option option = Option::CONTINUE;
	std::unique_ptr<GUIRenderer> renderer;
	GLuint dimTexture = 0; // 1x1 translucent black
};

#endif /* GAME_PAUSEMENU_H_ */
