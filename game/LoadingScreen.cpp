/*
 * LoadingScreen.cpp
 *
 * Author: Isaac
 */

#include "LoadingScreen.h"

#include <vector>

#include "../engine/GUIRenderer.h"
#include "../engine/GUITexture.h"
#include "../engine/Loader.h"

LoadingScreen::LoadingScreen() = default;

LoadingScreen::~LoadingScreen() = default;

void LoadingScreen::Draw(float progress) {
	if (!renderer) {
		renderer = std::make_unique<GUIRenderer>();
	}
	std::vector<GUITexture> guis;
	guis.emplace_back(Loader::LoadTexture("img/menu/logo/frame_60.png"), glm::vec2(0, 0.25f), glm::vec2(277.0f / 1280.0f, 143.0f / 720.0f) * 1.5f);
	guis.emplace_back(Loader::LoadTexture("img/hud/health_bar.png"), glm::vec2(-0.5f + progress * 0.5f, -0.35f), glm::vec2(0.5f * progress, 14.0f / 720.0f));
	guis.emplace_back(Loader::LoadTexture("img/menu/controls.png"), glm::vec2(0, -0.9f), glm::vec2(1, 50.0f / 720.0f));
	renderer->Render(guis);
}
