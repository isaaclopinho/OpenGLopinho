/*
 * IntroState.cpp
 */

#include "IntroState.h"

void IntroState::Update(float dt) {
	VideoPlayer::Playfile("videos/intro.ogv", Game::GetInstance()->window, Game::GetInstance()->renderer);
	Game::GetInstance()->AddState([] { return new MainMenuState(); });
}

void IntroState::Render() {
	glClearColor(0, 0, 0, 1.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
