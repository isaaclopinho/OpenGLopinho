/*
 * GameplayState.cpp
 */

#include "GameplayState.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

#include "../engine/Game.h"
#include "../engine/InputManager.h"
#include "../engine/Loader.h"
#include "../engine/MasterRenderer.h"
#include "Config.h"
#include "Enemy.h"
#include "Hitbox.h"
#include "Player.h"
#include "Projectile.h"
#include "Props.h"

namespace {
constexpr int ENEMY_MASK = Config::LAYER_FLOOR | Config::LAYER_WALL | Config::LAYER_PLAYER | Config::LAYER_PLAYER_ATTACK | Config::LAYER_ENEMY | Config::LAYER_ENEMY_ATTACK;
constexpr int PROJECTILE_MASK = Config::LAYER_FLOOR | Config::LAYER_WALL | Config::LAYER_PLAYER | Config::LAYER_PLAYER_ATTACK | Config::LAYER_ENEMY | Config::LAYER_BOSS;
constexpr int PLAYER_MASK = Config::LAYER_FLOOR | Config::LAYER_WALL | Config::LAYER_ENEMY | Config::LAYER_BOSS | Config::LAYER_ENEMY_ATTACK;

std::vector<std::string> SkyFaces(const std::string& sky) {
	std::vector<std::string> faces;
	for (const char* face : {"right", "left", "top", "bottom", "back", "front"}) {
		faces.push_back("img/skybox/" + sky + "/" + face + ".png");
	}
	return faces;
}
} // namespace

GameplayState::GameplayState(const std::string& sky, glm::vec4 fog)
	: sun(glm::vec3(-0.3f, 1.0f, 0.6f), glm::vec3(0.16f, 0.10f, 0.14f), glm::vec3(0.35f, 0.25f, 0.3f), glm::vec3(0.15f)),
	  spot(glm::vec3(0), glm::vec3(0, 0, -1), 13, glm::cos(glm::radians(12.5f)), glm::cos(glm::radians(17.5f)), glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(0.0f)),
	  shadowBuffer(2048, 2048) {
	Game* game = Game::GetInstance();
	game->BeginLoading();
	Enemy::ResetAttackTurns();

	MasterRenderer& renderer = MasterRenderer::GetInstance();
	renderer.ResetParticles();
	renderer.usingShadow = true;
	renderer.it = 0.45f;
	renderer.fog = fog;
	renderer.sbRenderer->SetSky(SkyFaces(sky));

	fbo = std::make_unique<Fbo>(game->width, game->height);
	output = std::make_unique<Fbo>(game->width, game->height, 1);
	postProcessing = std::make_unique<PostProcessing>();
	postProcessing->Init();

	smokeTexture = std::make_unique<ParticleTexture>(Loader::LoadTexture("img/particles/smoke.png"), 8, false);
	smoke = std::make_unique<ParticleSystem>(*smokeTexture, 0, 14, 0.05f, 1.2f);

	player = Player::GetInstance();
	player->SetWorld(&world);
	AddGameObject(player);
	world.AddPhysicsObject(player, Config::LAYER_PLAYER, PLAYER_MASK);

	swordBox = new Hitbox(btVector3(0, 10, 40), btVector3(0, 0, 0), btVector3(6, 8, 6));
	swordBox->owner = player;
	AddBody(swordBox, Config::LAYER_PLAYER_ATTACK, Config::LAYER_ENEMY | Config::LAYER_BOSS | Config::LAYER_ENEMY_ATTACK);

	camera.distanceFromTarget = 24;
	camera.pitch = 14;
	camera.vDist = -20;
	camera.angleAroundTarget = 180;
	SDL_SetRelativeMouseMode(SDL_TRUE); // the mouse turns the camera
}

void GameplayState::FinishLoading() {
	lastSafe = respawnPoint;
	Game::GetInstance()->EndLoading();
}

GameplayState::~GameplayState() {
	// every body leaves the world before the objects (and the world) go away
	for (GameObject* go : gameObjects) {
		if (auto* body = go->As<PhysicsObject>()) {
			world.RemovePhysicsObject(body);
		}
	}
	player->SetWorld(nullptr);
	fbo->CleanUp();
	output->CleanUp();
	postProcessing->CleanUp();
	MasterRenderer::GetInstance().fog = glm::vec4(0);
	MasterRenderer::GetInstance().ResetParticles();
}

// ---------------------------------------------------------------- building

void GameplayState::AddBody(PhysicsObject* object, int layer, int mask) {
	world.AddPhysicsObject(object, layer, mask);
	AddGameObject(object);
}

Prop* GameplayState::AddProp(const std::string& model, glm::vec3 centre, glm::vec3 halfExtents, int layer) {
	Prop* prop = new Prop(model, centre, halfExtents);
	AddBody(prop, layer, -1);
	return prop;
}

Prop* GameplayState::AddHazard(glm::vec3 centre, glm::vec3 halfExtents) {
	Prop* prop = AddProp("plasma", centre, halfExtents, Config::LAYER_FLOOR);
	hazards.insert(prop);
	return prop;
}

void GameplayState::AddDecoration(const std::string& model, glm::vec3 centre, glm::vec3 halfExtents, glm::vec4 tint, float pulse) {
	Decoration* d = new Decoration(model, centre, halfExtents);
	d->baseTint = tint;
	d->pulse = pulse;
	AddGameObject(d);
}

void GameplayState::AddTorii(glm::vec3 base, float halfWidth, float height) {
	// two vermilion pillars (solid), the black top beam (kasagi) and the tie beam (nuki)
	for (float side : {-1.0f, 1.0f}) {
		AddProp("lacquer", base + glm::vec3(side * halfWidth, height / 2, 0), glm::vec3(2.2f, height / 2, 2.2f), Config::LAYER_WALL);
		AddDecoration("stone_block", base + glm::vec3(side * halfWidth, 1.2f, 0), glm::vec3(3.2f, 1.2f, 3.2f));
	}
	AddDecoration("lacquer_black", base + glm::vec3(0, height + 2.2f, 0), glm::vec3(halfWidth + 9, 1.6f, 3.0f));
	AddDecoration("lacquer", base + glm::vec3(0, height - 0.2f, 0), glm::vec3(halfWidth + 6, 1.4f, 2.4f));
	AddDecoration("lacquer", base + glm::vec3(0, height - 7.0f, 0), glm::vec3(halfWidth + 2, 1.0f, 1.6f));
	AddDecoration("lacquer_black", base + glm::vec3(0, height - 3.6f, 0), glm::vec3(1.6f, 2.4f, 1.8f)); // plaque
}

Shrine* GameplayState::AddShrine(glm::vec3 position) {
	Shrine* shrine = new Shrine(position, 0);
	shrines.push_back(shrine);
	AddGameObject(shrine);
	return shrine;
}

void GameplayState::AddLight(glm::vec3 position, glm::vec3 colour, float range) {
	lights.emplace_back(position, (int)range, colour * 0.15f, colour, colour * 0.5f);
}

Enemy* GameplayState::SpawnEnemy(EnemyKind kind, glm::vec3 position) {
	Enemy* enemy = new Enemy(kind, position, this);
	AddBody(enemy, Config::LAYER_ENEMY, ENEMY_MASK);
	SpawnBurst(position, 6);
	return enemy;
}

int GameplayState::LivingEnemies() const {
	int count = 0;
	for (GameObject* go : gameObjects) {
		if (auto* enemy = go->As<Enemy>(); enemy && !enemy->IsDying() && !enemy->Remove()) {
			count++;
		}
	}
	return count;
}

// ---------------------------------------------------------------- CombatContext

void GameplayState::SpawnProjectile(btVector3 from, btVector3 velocity, int damage, PhysicsObject* shooter) {
	AddBody(new Projectile(from, velocity, damage, shooter), Config::LAYER_ENEMY_ATTACK, PROJECTILE_MASK);
}

void GameplayState::SpawnBurst(glm::vec3 position, int count) {
	for (int i = 0; i < count; i++) {
		smoke->EmitParticle(position + glm::vec3(rand() % 7 - 3, rand() % 4, rand() % 7 - 3));
	}
}

void GameplayState::SpawnHealingOrb(glm::vec3 position) {
	AddGameObject(new HealingOrb(position));
}

void GameplayState::ShakeCamera(float seconds, float strength) {
	camera.Shake(seconds, strength);
}

// ---------------------------------------------------------------- update

void GameplayState::UpdateShrines() {
	glm::vec3 p = Maths::BulletToGlm(player->GetWorldPosition());
	for (Shrine* shrine : shrines) {
		if (!shrine->IsLit() && std::abs(p.z - shrine->Position().z) < 25.0f) {
			shrine->Light();
			respawnPoint = shrine->SpawnPoint();
			player->Heal(player->GetMaxHP()); // a moment of rest
			hud.ShowBanner("banner_shrine", 2.5f);
			SpawnBurst(shrine->Position() + glm::vec3(0, 14, 0), 8);
		}
	}
}

void GameplayState::UpdateDeath(float dt) {
	if (deathTimer < 0) {
		if (!player->IsDead()) {
			fade = std::max(0.0f, fade - dt * 1.5f);
			return;
		}
		deathTimer = 0;
	}
	deathTimer += dt;
	if (deathTimer > 0.9f && deathTimer - dt <= 0.9f) {
		hud.ShowBanner("banner_died", 2.6f);
	}
	fade = glm::clamp((deathTimer - 1.6f) / 0.8f, 0.0f, 1.0f);
	if (deathTimer >= 2.6f) {
		player->Revive(Maths::GlmToBullet(respawnPoint));
		lastSafe = respawnPoint;
		OnPlayerRespawn();
		deathTimer = -1;
	}
}

void GameplayState::UpdateHazards(float dt) {
	hazardFade = std::max(0.0f, hazardFade - dt * 2.5f);
	if (player->IsDead()) {
		return;
	}
	glm::vec3 p = Maths::BulletToGlm(player->GetWorldPosition());
	PhysicsObject* ground = player->Ground();
	const bool onHazard = ground != nullptr && hazards.count(ground) > 0;
	if (onHazard || p.y < killHeight) {
		player->LoseHP(onHazard ? HazardTuning::PLASMA_DAMAGE : HazardTuning::FALL_DAMAGE, player->GetWorldPosition());
		if (!player->IsDead()) {
			player->Teleport(Maths::GlmToBullet(lastSafe));
			hazardFade = 0.8f;
		}
		return;
	}
	// remember solid footing (not hazards, not moving platforms) to return the player there
	safeTimer += dt;
	if (ground != nullptr && !ground->Is<MovingPlatform>() && safeTimer > 0.25f) {
		safeTimer = 0;
		lastSafe = p + glm::vec3(0, 2, 0);
	}
}

void GameplayState::Update(float dt) {
	if (pauseMenu.Update()) {
		return;
	}
	time += dt;
	Game* game = Game::GetInstance();
	InputManager& input = InputManager::GetInstance();

	MasterRenderer::GetInstance().UpdateAllParticles(dt, camera);

	CollectRemoved([this](GameObject* go) {
		if (auto* body = go->As<PhysicsObject>()) {
			world.RemovePhysicsObject(body);
		}
	});
	for (size_t i = 0; i < gameObjects.size(); i++) { // objects may spawn others while updating
		gameObjects[i]->Update(dt);
	}
	world.UpdateWorld(dt);

	UpdateGameplay(dt);
	UpdateHazards(dt);
	UpdateDeath(dt);

	glm::vec3 impact;
	if (player->ConsumePlungeImpact(impact)) {
		SpawnBurst(impact, 12);
		camera.Shake(0.25f, 1.2f);
	}

	camera.UpdateThirdPerson(dt, player->entity.position, player->GetPlayerRot().z, player->CameraFollowAmount());
	player->SetCameraForward(camera.GroundForward());
	if (player->ConsumeHitConfirm()) {
		camera.Shake(0.18f, 0.5f);
	}

	if (game->IsDevMode()) {
		if (input.KeyPress(SDLK_h)) {
			player->LoseHP(10, player->GetWorldPosition());
		}
		if (input.KeyPress(SDLK_p)) {
			glm::vec3 p = player->entity.position;
			std::cout << p.x << " " << p.y << " " << p.z << std::endl;
		}
	}

	hud.SetFade(std::max({fade, hazardFade, stateFade}));
	hud.Update(dt, *player);
}

void GameplayState::Render() {
	for (GameObject* go : gameObjects) {
		go->Render();
	}

	MasterRenderer& renderer = MasterRenderer::GetInstance();
	shadowBuffer.Update(player->entity.position, sun.direction, camera.GroundForward()); // shadow area follows the player
	shadowBuffer.RenderSceneOnBuffer();
	shadowBuffer.BindShadowMap();

	// the shader takes 24 point lights: the ones nearest the player (lit shrines included)
	std::vector<PointLight> frameLights = lights;
	for (Shrine* shrine : shrines) {
		if (shrine->IsLit()) {
			float flicker = 0.9f + 0.1f * std::sin(time * 13.0f);
			glm::vec3 c = glm::vec3(1.0f, 0.7f, 0.35f) * flicker;
			frameLights.emplace_back(shrine->Position() + glm::vec3(0, 14, 0), 90, c * 0.15f, c, c * 0.5f);
		}
	}
	const glm::vec3 eye = player->entity.position;
	std::sort(frameLights.begin(), frameLights.end(), [&](const PointLight& a, const PointLight& b) {
		return glm::length(a.position - eye) < glm::length(b.position - eye);
	});
	if (frameLights.size() > 24) {
		frameLights.resize(24, frameLights[0]);
	}

	fbo->BindFrameBuffer();
	renderer.Render(spot, frameLights, sun, camera);
	fbo->UnbindFrameBuffer();
	fbo->ResolveToFbo(*output);
	postProcessing->DoPostProcessing(output->colourTexture);

	hud.Render();
	pauseMenu.Render();
}
