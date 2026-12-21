/*
 * BossState.cpp
 */

#include "BossState.h"

#include <cmath>

#include "../engine/Game.h"
#include "../engine/InputManager.h"
#include "../engine/VideoPlayer.h"
#include "Boss.h"
#include "Config.h"
#include "Enemy.h"
#include "MainMenuState.h"
#include "Player.h"
#include "Projectile.h"
#include "Props.h"

namespace {
constexpr float FLOOR_TOP = 1.0f;
constexpr float HALF = 160.0f; // the terrace: a square of 320 x 320
} // namespace

BossState::BossState()
	: GameplayState("eclipse", glm::vec4(0.10f, 0.03f, 0.08f, 0.0018f)) {
	sun = DirectionalLight(glm::vec3(0.3f, 0.9f, -0.5f), glm::vec3(0.30f, 0.18f, 0.26f), glm::vec3(0.55f, 0.32f, 0.38f), glm::vec3(0.25f));
	MasterRenderer::GetInstance().it = 0.65f;
	BuildArena();

	glm::vec3 spawn(0, FLOOR_TOP + 7, -120);
	SetRespawnPoint(spawn);
	player->Revive(Maths::GlmToBullet(spawn));
	player->limitX = glm::vec2(-HALF + 6, HALF - 6);
	player->limitZ = glm::vec2(-HALF + 6, HALF - 6);
	killHeight = -40;

	boss = new Boss(glm::vec3(0, FLOOR_TOP, 40), this, &hud);
	AddBody(boss, Config::LAYER_BOSS, Config::LAYER_PLAYER | Config::LAYER_PLAYER_ATTACK | Config::LAYER_ENEMY_ATTACK);

	music = std::make_unique<AudioSource>("music/boss.wav", true, false);
	music->Play();
	hud.SetObjective("objective_king");
	FinishLoading();
}

BossState::~BossState() {
	music->Stop();
}

void BossState::BuildArena() {
	// floor: physics in one piece, stone tiles to look at
	Prop* floor = new Prop("stone_block", glm::vec3(0, 0, 0), glm::vec3(HALF, FLOOR_TOP, HALF));
	floor->entity->visible = false;
	AddBody(floor, Config::LAYER_FLOOR, -1);
	const float tile = 40.0f;
	for (float x = -HALF + tile / 2; x < HALF; x += tile) {
		for (float z = -HALF + tile / 2; z < HALF; z += tile) {
			AddDecoration("stone_block", glm::vec3(x, FLOOR_TOP - 1.0f, z), glm::vec3(tile / 2 - 0.3f, 1.0f, tile / 2 - 0.3f));
		}
	}
	// a darker inner circle of tiles under the throne
	AddDecoration("lacquer_black", glm::vec3(0, FLOOR_TOP - 0.85f, 40), glm::vec3(36, 1.0f, 36));

	// low wall around the terrace (it can be jumped: beyond it, the fall)
	for (int side = 0; side < 4; side++) {
		glm::vec3 c = side == 0 ? glm::vec3(0, 0, HALF) : side == 1 ? glm::vec3(0, 0, -HALF)
													  : side == 2   ? glm::vec3(HALF, 0, 0)
																	: glm::vec3(-HALF, 0, 0);
		glm::vec3 h = side < 2 ? glm::vec3(HALF, 3, 3) : glm::vec3(3, 3, HALF);
		AddProp("stone_block", c + glm::vec3(0, FLOOR_TOP + 3, 0), h, Config::LAYER_WALL);
	}
	// braziers at the corners and the middle of each side
	for (float x : {-1.0f, 0.0f, 1.0f}) {
		for (float z : {-1.0f, 0.0f, 1.0f}) {
			if (x == 0 && z <= 0) { // the middle, and the entrance (by the torii)
				continue;
			}
			glm::vec3 p(x * (HALF - 14), FLOOR_TOP, z * (HALF - 14));
			AddProp("stone_block", p + glm::vec3(0, 9, 0), glm::vec3(4, 9, 4), Config::LAYER_WALL);
			AddDecoration("lantern_light", p + glm::vec3(0, 20, 0), glm::vec3(3.2f, 2.0f, 3.2f), glm::vec4(1.0f, 0.4f, 0.1f, 0.6f), 9.0f);
			AddLight(p + glm::vec3(0, 26, 0), glm::vec3(1.0f, 0.35f, 0.12f), 130);
		}
	}
	// the torii the player came through
	AddTorii(glm::vec3(0, FLOOR_TOP, -HALF + 20), 30, 40);
	// the throne's backdrop
	AddDecoration("lacquer", glm::vec3(0, FLOOR_TOP + 28, HALF - 8), glm::vec3(40, 28, 3));
	AddDecoration("lacquer_black", glm::vec3(0, FLOOR_TOP + 58, HALF - 8), glm::vec3(48, 2.5f, 5));
	AddDecoration("barrier", glm::vec3(0, FLOOR_TOP + 30, HALF - 12), glm::vec3(26, 18, 0.5f), glm::vec4(1.0f, 0.2f, 0.1f, 0.5f), 2.0f);
	AddLight(glm::vec3(0, 40, 40), glm::vec3(0.8f, 0.25f, 1.0f), 200);
}

void BossState::OnPlayerRespawn() {
	for (GameObject* go : gameObjects) {
		if (go->Is<Enemy>() || go->Is<Projectile>()) {
			go->RequestRemove();
		}
	}
	Enemy::ResetAttackTurns();
	boss->Reset();
	music->Stop();
	music->Play();
}

void BossState::UpdateGameplay(float dt) {
	music->Update(dt);
	InputManager& input = InputManager::GetInstance();
	if (Game::GetInstance()->IsDevMode()) {
		if (input.KeyPress(SDLK_o)) {
			boss->OnReflectedOrb();
			for (int i = 0; i < 5; i++) {
				boss->OnReflectedOrb();
			}
		}
	}
	// faster music when he is enraged
	music->SetPitch(boss->Phase() == 3 ? 1.06f : 1.0f);

	if (boss->IsDying() && victoryTimer < 0) {
		victoryTimer = 0;
		for (GameObject* go : gameObjects) {
			if (auto* e = go->As<Enemy>(); e && !e->IsDying()) {
				e->ReceiveDamage(1000); // his guard falls with him
			}
		}
		music->FadeOut(3.5f);
	}
	if (victoryTimer >= 0) {
		victoryTimer += dt;
		stateFade = glm::clamp((victoryTimer - 4.5f) / 1.2f, 0.0f, 1.0f);
		if (victoryTimer > 5.9f) {
			music->Stop();
			Game* game = Game::GetInstance();
			VideoPlayer::Playfile("videos/ending.ogv", game->window, game->renderer);
			game->AddState([] { return new MainMenuState(); });
			victoryTimer = -100; // once
		}
	}
}
