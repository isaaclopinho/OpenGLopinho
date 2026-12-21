/*
 * PrologueState.cpp
 */

#include "PrologueState.h"

void PrologueState::Update(float dt) {
	VideoPlayer::Playfile("videos/prologue.ogv", Game::GetInstance()->window, Game::GetInstance()->renderer);
	InputManager::GetInstance().ResetState();
	Game::GetInstance()->AddState([] { return new LevelState(); });
}

void PrologueState::Render() {
	glClearColor(0, 0, 0, 1.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
