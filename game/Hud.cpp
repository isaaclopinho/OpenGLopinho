/*
 * Hud.cpp
 */

#include "Hud.h"

#include <cmath>

#include "../engine/Loader.h"
#include "Player.h"

namespace {
constexpr float SCREEN_W = 1280.0f;
constexpr float SCREEN_H = 720.0f;

// fade in, hold, fade out over `duration`
float TimedAlpha(float time, float duration) {
	if (duration <= 0 || time >= duration) {
		return 0;
	}
	const float in = 0.25f, out = 0.6f;
	return std::min({1.0f, time / in, (duration - time) / out});
}
} // namespace

Hud::Image Hud::Load(const std::string& name) {
	Image image;
	if (name.empty()) {
		return image;
	}
	image.texture = Loader::LoadTexture("img/hud/" + name + ".png");
	GLint w = 0, h = 0;
	glBindTexture(GL_TEXTURE_2D, image.texture);
	glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &w);
	glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &h);
	image.size = glm::vec2((float)w, (float)h);
	return image;
}

Hud::Hud() {
	healthBar = Load("health_bar");
	playerFrame = Load("player_frame");
	bossBar = Load("boss_health_bar");
	bossFrame = Load("boss_frame");
	vignette = Load("damage_vignette");
	black = Load("black");
}

void Hud::SetObjective(const std::string& name) {
	objective = Load(name);
	objectiveTime = 0;
}

void Hud::ShowHint(const std::string& name, float seconds) {
	Image image = Load(name);
	hint.texture = image.texture;
	hint.size = image.size;
	hint.time = 0;
	hint.duration = seconds;
}

void Hud::ShowBanner(const std::string& name, float seconds) {
	Image image = Load(name);
	banner.texture = image.texture;
	banner.size = image.size;
	banner.time = 0;
	banner.duration = seconds;
}

void Hud::SetEnemiesLeft(int count) {
	if (count == enemiesLeft) {
		return;
	}
	enemiesLeft = count;
	enemies = count >= 0 ? Load("enemies_" + std::to_string(std::min(count, 20))) : Image();
}

void Hud::SetBossHealth(float fraction) {
	bossHealth = fraction;
}

void Hud::Update(float dt, Player& player) {
	objectiveTime += dt;
	hint.time += dt;
	banner.time += dt;
	playerHealth = player.GetMaxHP() > 0 ? (float)player.GetHP() / (float)player.GetMaxHP() : 0;
	// the bars slide to the new value instead of jumping
	shownPlayerHealth += (playerHealth - shownPlayerHealth) * (1 - std::exp(-10 * dt));
	if (bossHealth >= 0) {
		shownBossHealth += (bossHealth - shownBossHealth) * (1 - std::exp(-6 * dt));
	}
	hurt = std::max(0.0f, 1.0f - player.TimeSinceHurt() / 0.6f);
	lowHealthPulse += dt;
}

void Hud::Add(const Image& image, glm::vec2 centre, float alpha, float scale) {
	if (image.texture == 0 || alpha <= 0.001f) {
		return;
	}
	frame.emplace_back(image.texture, centre, glm::vec2(image.size.x / SCREEN_W, image.size.y / SCREEN_H) * scale, alpha);
}

void Hud::Render() {
	frame.clear();

	// damage vignette, stronger when hurt, a slow pulse at low health
	float v = hurt * 0.55f;
	if (playerHealth < 0.3f && playerHealth > 0) {
		v = std::max(v, 0.35f + 0.2f * std::sin(lowHealthPulse * 4.0f));
	}
	if (v > 0) {
		frame.emplace_back(vignette.texture, glm::vec2(0), glm::vec2(1, 1), v);
	}

	// player health: the bar shrinks towards its left end
	const float barW = 450.0f / SCREEN_W, barH = 28.0f / SCREEN_H;
	const float h = glm::clamp(shownPlayerHealth, 0.0f, 1.0f);
	if (h > 0) {
		frame.emplace_back(healthBar.texture, glm::vec2(-0.40f - barW * (1 - h), 0.77f), glm::vec2(barW * h, barH), 1.0f);
	}
	frame.emplace_back(playerFrame.texture, glm::vec2(-0.5f, 0.77f), glm::vec2(620.0f / SCREEN_W, 168.0f / SCREEN_H), 1.0f);

	// boss health, at the bottom
	if (bossHealth >= 0) {
		const float bw = 682.0f / SCREEN_W, bh = 26.0f / SCREEN_H;
		const float b = glm::clamp(shownBossHealth, 0.0f, 1.0f);
		if (b > 0) {
			frame.emplace_back(bossBar.texture, glm::vec2(bw * (1 - b), -0.88f), glm::vec2(bw * b, bh), 1.0f);
		}
		frame.emplace_back(bossFrame.texture, glm::vec2(0, -0.88f), glm::vec2(720.0f / SCREEN_W, 48.0f / SCREEN_H), 1.0f);
	}

	// objective, top right: slides in from the right
	if (objective.texture) {
		float slide = std::min(1.0f, objectiveTime / 0.5f);
		slide = 1 - (1 - slide) * (1 - slide);
		float x = 1.0f - objective.size.x / SCREEN_W - 0.03f + (1 - slide) * 0.6f;
		Add(objective, glm::vec2(x, 0.78f), slide);
	}
	if (enemiesLeft >= 0) {
		Add(enemies, glm::vec2(1.0f - enemies.size.x / SCREEN_W - 0.03f, 0.62f), 1.0f);
	}

	// hint, bottom centre; banner, centre
	float ha = TimedAlpha(hint.time, hint.duration);
	if (ha > 0) {
		frame.emplace_back(hint.texture, glm::vec2(0, bossHealth >= 0 ? -0.7f : -0.8f), glm::vec2(hint.size.x / SCREEN_W, hint.size.y / SCREEN_H), ha);
	}
	float ba = TimedAlpha(banner.time, banner.duration);
	if (ba > 0) {
		float grow = 1.0f + 0.04f * (1 - std::min(1.0f, banner.time / 0.4f));
		frame.emplace_back(banner.texture, glm::vec2(0, 0.25f), glm::vec2(banner.size.x / SCREEN_W, banner.size.y / SCREEN_H) * grow, ba);
	}

	if (fade > 0.001f) {
		frame.emplace_back(black.texture, glm::vec2(0), glm::vec2(1, 1), std::min(1.0f, fade));
	}
	renderer.Render(frame);
}
