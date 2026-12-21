/*
 * Hud.h
 *
 * The playable states' screen overlay: health bars (player and boss), the current
 * objective, timed hints and banners, the enemies left in an arena, the red damage
 * vignette and full-screen fades. The texts are images from tools/make_hud.py.
 */

#ifndef GAME_HUD_H_
#define GAME_HUD_H_

#include <string>
#include <vector>

#include <GL/glew.h>
#include <glm/glm.hpp>

#include "../engine/GUIRenderer.h"
#include "../engine/GUITexture.h"

class Player;

class Hud {
public:
	Hud();

	// name: an image of img/hud/ without the extension ("" hides it)
	void SetObjective(const std::string& name);
	void ShowHint(const std::string& name, float seconds);
	void ShowBanner(const std::string& name, float seconds);
	// < 0 hides the counter
	void SetEnemiesLeft(int count);
	// < 0 hides the boss bar
	void SetBossHealth(float fraction);
	// 0 clear .. 1 black
	void SetFade(float alpha) { fade = alpha; }

	void Update(float dt, Player& player);
	void Render();

private:
	struct Timed {
		GLuint texture = 0;
		glm::vec2 size = glm::vec2(0);
		float time = 0, duration = 0;
	};
	struct Image {
		GLuint texture = 0;
		glm::vec2 size = glm::vec2(0); // pixels
	};

	static Image Load(const std::string& name);
	// at (x, y) in [-1, 1] screen coordinates, the image's native size on a 1280x720 screen
	void Add(const Image& image, glm::vec2 centre, float alpha, float scale = 1.0f);

	GUIRenderer renderer;
	std::vector<GUITexture> frame; // what Render draws this frame

	Image healthBar, playerFrame, bossBar, bossFrame, vignette, black;
	Image objective;
	float objectiveTime = 0;
	Timed hint, banner;
	Image enemies;
	int enemiesLeft = -1;
	float playerHealth = 1, shownPlayerHealth = 1;
	float bossHealth = -1, shownBossHealth = 1;
	float hurt = 0; // vignette strength
	float lowHealthPulse = 0;
	float fade = 0;
};

#endif /* GAME_HUD_H_ */
