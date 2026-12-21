/*
 * LevelState.cpp
 */

#include "LevelState.h"

#include "Config.h"

LevelState::LevelState()
	: shadowBuffer(2048, 2048), phyWorld() {
	Game::GetInstance()->BeginLoading();
	smokeTexture = new ParticleTexture(Loader::LoadTexture("img/particles/smoke.png"), 8, false);
	ps = new ParticleSystem(*smokeTexture, 3, 12, 0.1f, 8);
	ps->type = 1;
	// Shadows and PostProcessing
	fbo = new Fbo(Game::GetInstance()->width, Game::GetInstance()->height);
	output = new Fbo(Game::GetInstance()->width, Game::GetInstance()->height, 1);
	postProcessing = new PostProcessing();
	postProcessing->Init();
	MasterRenderer::GetInstance().usingShadow = true;
	MasterRenderer::GetInstance().it = 0.4f;

	// Initialize Physics
	// temporary physics ground for testing purposes

	ground = new PhysicsObject(0, PhysicsShape::BOX, btVector3(0, 0, 0), btVector3(0, 0, 0), btVector3(200, 1, 1000), btVector3(0, 0, 0), new Entity(Loader::LoadModel("models/street/street.dae"), glm::vec3(0, 1, 0), glm::vec3(-90, 0, 0), glm::vec3(1, 1, 1) * 900.0f, "", true));

	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street/street.dae"), glm::vec3(0, 0, 0), glm::vec3(-90, 0, 0), glm::vec3(1500, 1500, 1500), "", true)));

	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_steps/house_steps.dae"), glm::vec3(73, -2, -51), glm::vec3(0, 90, 0), 10.5f * glm::vec3(1.35f, 1, 1), "", true)));

	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(70, 29.5f, 0), glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_frame/house_frame.dae"), glm::vec3(71, 0, 74), glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(70, 29.5f, 153), glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));

	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(70, 29.5f, 221), glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_frame/house_frame.dae"), glm::vec3(71, 0, 288), glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(70, 29.5f, 356), glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_room/house_room.dae"), glm::vec3(86, -3, 418), glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));

	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(69, 29.5f, 485), glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_frame/house_frame.dae"), glm::vec3(71, 0, 549), glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));

	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_frame/house_frame.dae"), glm::vec3(-71, 0, -37), glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(-70, 29.5f, 30), glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_room/house_room.dae"), glm::vec3(-86, -3, 110), glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(-70, 29.5f, 175), glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_steps/house_steps.dae"), glm::vec3(-73, -2, 226), glm::vec3(0, -90, 0), 10.5f * glm::vec3(1.5f, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_frame/house_frame.dae"), glm::vec3(-71, 0, 292), glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_room/house_room.dae"), glm::vec3(-86, -3, 372), glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(-70, 29.5f, 435), glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_frame/house_frame.dae"), glm::vec3(-71, 0, 503.8f), glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(-70, 29.5f, 568), glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));

	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(65, 0, 29.95), glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(61, 0, 188.76), glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(60, 0, 325.656), glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(60, 0, 456.175), glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(65, 0, 598.802), glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));

	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(-65, 0, 1.4), glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(-57, 0, 144.7), glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(-57, 0, 248.821), glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(-58, 0, 408.41), glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(-63, 0, 536.892), glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));

	glm::vec3 offset = glm::vec3(0, 0, 680);
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/wall/wall.dae"), glm::vec3(0, 0, -120) - offset, glm::vec3(0, 0, 90), glm::vec3(50, 100, 20), "", true)));

	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_steps/house_steps.dae"), glm::vec3(73, -2, -51) - offset, glm::vec3(0, 90, 0), 10.5f * glm::vec3(1.35f, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(70, 29.5f, 0) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_frame/house_frame.dae"), glm::vec3(71, 0, 74) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_room/house_room.dae"), glm::vec3(86, -3, 153) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(70, 29.5f, 221) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_frame/house_frame.dae"), glm::vec3(71, 0, 288) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(70, 29.5f, 356) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_room/house_room.dae"), glm::vec3(86, -3, 418) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(69, 29.5f, 485) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_frame/house_frame.dae"), glm::vec3(71, 0, 549) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_frame/house_frame.dae"), glm::vec3(-71, 0, -37) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(-70, 29.5f, 30) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_room/house_room.dae"), glm::vec3(-86, -3, 110) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(-70, 29.5f, 175) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_steps/house_steps.dae"), glm::vec3(-73, -2, 226) - offset, glm::vec3(0, -90, 0), 10.5f * glm::vec3(1.5f, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_frame/house_frame.dae"), glm::vec3(-71, 0, 292) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_room/house_room.dae"), glm::vec3(-86, -3, 372) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(-70, 29.5f, 435) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_frame/house_frame.dae"), glm::vec3(-71, 0, 503.8f) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/house_01/house_01.dae"), glm::vec3(-70, 29.5f, 568) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(65, 0, 29.95) - offset, glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(61, 0, 188.76) - offset, glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(60, 0, 325.656) - offset, glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(60, 0, 456.175) - offset, glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(65, 0, 598.802) - offset, glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(-65, 0, 1.4) - offset, glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(-57, 0, 144.7) - offset, glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(-57, 0, 248.821) - offset, glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(-58, 0, 408.41) - offset, glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street_lamp/street_lamp.dae"), glm::vec3(-63, 0, 536.892) - offset, glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));

	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/pyramid/pyramid.dae"), glm::vec3(0, 195, 850), glm::vec3(0, 180, 0), glm::vec3(1, 1, 1) * 2.0f, "", true)));

	glm::vec3 offset2 = glm::vec3(24, 0, 0);

	std::vector<glm::vec3> posPostes = {
		glm::vec3(65, 0, 29.95) - offset2,
		glm::vec3(61, 0, 188.76) - offset2,
		glm::vec3(60, 0, 325.656) - offset2,
		glm::vec3(60, 0, 456.175) - offset2,
		glm::vec3(65, 0, 598.802) - offset2,
		glm::vec3(-65, 0, 1.4) + offset2,
		glm::vec3(-57, 0, 144.7) + offset2,
		glm::vec3(-57, 0, 248.821) + offset2,
		glm::vec3(-58, 0, 408.41) + offset2,
		glm::vec3(-63, 0, 536.892) + offset2,
		glm::vec3(65, 0, 29.95) - offset - offset2,
		glm::vec3(61, 0, 188.76) - offset - offset2,
		glm::vec3(60, 0, 325.656) - offset - offset2,
		glm::vec3(60, 0, 456.175) - offset - offset2,
		glm::vec3(65, 0, 598.802) - offset - offset2,
		glm::vec3(-65, 0, 1.4) - offset + offset2,
		glm::vec3(-57, 0, 144.7) - offset + offset2,
		glm::vec3(-57, 0, 248.821) - offset + offset2,
		glm::vec3(-58, 0, 408.41) - offset + offset2,
		glm::vec3(-63, 0, 536.892) - offset + offset2};

	for (auto posPoste : posPostes) {
		pointLights.emplace_back(PointLight(posPoste, 160, glm::vec3(1, 0, 0) * 1.0f, glm::vec3(1, 1, 1), glm::vec3(1, 1, 1)));
	}

	phyWorld.AddPhysicsObject(ground, Config::LAYER_FLOOR);
	player = Player::GetInstance();
	player->ResetForNewLevel(btVector3(0, 1, -700)); // a new game starts here
	SDL_SetRelativeMouseMode(SDL_TRUE); // the mouse turns the camera
	player->limitZ = glm::vec2(-700, 720);
	player->limitX = glm::vec2(-50, 50);

	AddGameObject(player);

	camera.distanceFromTarget = 20;
	camera.pitch = 12;
	camera.vDist = -20;
	camera.angleAroundTarget = 180;
	phyWorld.AddPhysicsObject(player, Config::LAYER_PLAYER, Config::LAYER_FLOOR | Config::LAYER_WALL | Config::LAYER_ENEMY | Config::LAYER_ENEMY_ATTACK);
	// BOX debugdraw
	Hitbox* playerHitbox = new Hitbox(btVector3(0, 10, 40), btVector3(0, 0, 0), btVector3(5, 8, 5));
	playerHitbox->owner = player;
	phyWorld.AddPhysicsObject(playerHitbox, Config::LAYER_PLAYER_ATTACK, Config::LAYER_ENEMY | Config::LAYER_BOSS);
	AddGameObject(playerHitbox);

	for (auto enemyPosition : enemyPositions) {
		InstantiateEnemy(enemyPosition);
	}

	// HUD

	GLuint healthBar = Loader::LoadTexture("img/hud/health_bar.png");
	guiTextures.emplace_back(GUITexture(healthBar, glm::vec2(-0.40, 0.77), glm::vec2(450.0 / 1280.0, 28.0 / 720.0)));

	GLuint playerFrame = Loader::LoadTexture("img/hud/player_frame.png");
	guiTextures.emplace_back(GUITexture(playerFrame, glm::vec2(HP_BAR_X, 0.77), glm::vec2(620.0 / 1280.0, 168.0 / 720.0)));

	street = std::make_unique<AudioSource>("music/street.wav", true, false);
	street->SetGain(1);
	street->Play();
	for (int i = 0; i < 6; ++i) {
		char buildupFile[100];
		sprintf(buildupFile, "music/buildup_%d.wav", i + 1);
		buildups[i] = std::make_unique<AudioSource>(buildupFile, true, false);
		buildups[i]->SetGain(0);
	}
	for (int i = 0; i < 5; ++i) {
		char taikoFile[100];
		sprintf(taikoFile, "music/combat_taiko_%d.wav", i + 1);
		combatTaikos[i] = std::make_unique<AudioSource>(taikoFile, true, false);
		combatTaikos[i]->SetGain(0);
	}
	combat = std::make_unique<AudioSource>("music/combat.wav", true, false);
	combatEnd = std::make_unique<AudioSource>("music/combat_taiko_end.wav", false, false);
	enteredCombat = killedEveryone = false;
	buildupCompassTimer = 0;
	attackTaikoCompassTimer = 0;
	currentTaiko = 0;
	firstUpdate = true;
	Game::GetInstance()->EndLoading();
}

LevelState::~LevelState() {
	// the player (a singleton) and the ground are not in the state's object list
	phyWorld.RemovePhysicsObject(player);
	phyWorld.RemovePhysicsObject(ground);
	delete ground;
	fbo->CleanUp();
	output->CleanUp();
	postProcessing->CleanUp();
	delete fbo;
	delete output;
	delete postProcessing;
	delete ps;
	delete smokeTexture;
}

void LevelState::Update(float dt) {
	if (pauseMenu.Update()) {
		return;
	}
	if (portal) {
		ps->Update(dt, glm::vec3(0, 0, player->limitZ.y - 10));
	}

	MasterRenderer::GetInstance().UpdateAllParticles(dt, camera);

	bool buildupCompassEnd = false;
	bool taikoCompassEnd = false;
	if (firstUpdate) {
		buildupCompassTimer = 0;
		attackTaikoCompassTimer = 0;
		for (const auto& buildup : buildups) {
			buildup->Play();
		}
		firstUpdate = false;
	} else {
		buildupCompassTimer += dt;
		if (buildupCompassTimer > 1.844 * 2) {
			buildupCompassTimer -= 1.844 * 2;
			buildupCompassEnd = true;
		}
		attackTaikoCompassTimer += dt;
		if (attackTaikoCompassTimer > 4.304) {
			attackTaikoCompassTimer -= 4.304;
			taikoCompassEnd = true;
		}
	}

	street->Update(dt);
	for (const auto& buildup : buildups) {
		buildup->Update(dt);
	}
	for (const auto& combatTaiko : combatTaikos) {
		combatTaiko->Update(dt);
	}
	combat->Update(dt);
	combatEnd->Update(dt);

	dangerDistance = glm::clamp(enemyPositions[0].z - player->entity.position.z, 0.0f, 700.0f);

	if (!enteredCombat) {
		float maxDist = 500, minDist = 200;
		float percentage = 1 - (dangerDistance - minDist) / (maxDist - minDist);
		if (dangerDistance > maxDist) {
			street->SetGain(1);
			for (const auto& buildup : buildups) {
				buildup->SetGain(0);
			}
		} else if (dangerDistance > minDist) {
			street->SetGain((1 - percentage));
			for (const auto& buildup : buildups) {
				buildup->SetGain(0);
			}
			for (int i = 0; i < 6; ++i) {
				if (percentage < (i + 1) / 6.0) {
					buildups[i]->SetGain(1);
					break;
				}
			}
		} else if (!firstUpdate and dangerDistance < minDist / 2 && buildupCompassEnd) {
			enteredCombat = true;
			street->FadeOut();
			for (const auto& buildup : buildups) {
				buildup->Stop();
			}
			for (const auto& combatTaiko : combatTaikos) {
				combatTaiko->Play();
			}
			combat->Play();
			combatTaikos[0]->SetGain(1);
			currentTaiko = 0;
		}
	} else if (!killedEveryone) {
		float enemyPercentage = (float)enemiesCount / (float)enemyPositions.size();
		int k = 4;
		for (int step = 1; step <= 5; step++) {
			if (enemyPercentage <= step * 0.2f + 1e-4f) {
				if (currentTaiko != k && taikoCompassEnd) {
					combatTaikos[currentTaiko]->FadeOut(0.5);
					combatTaikos[k]->FadeIn(1, 0.5);
					currentTaiko = k;
				}
				break;
			}
			--k;
		}
		if (enemiesCount <= 0) {
			killedEveryone = true;
			combatTaikos[currentTaiko]->FadeOut();
			combat->FadeOut();
			street->FadeIn(1, 3);
			combatEnd->Play();
		}
	}

	if (enemiesCount <= 0 && !portal) {
		portal = true;
	}
	if (portal) {
		if (player->entity.position.z >= player->limitZ.y - 10 && player->entity.position.x >= -10 && player->entity.position.x <= 10) {
			{
				phyWorld.RemovePhysicsObject(player);
				InputManager::GetInstance().ResetState();
				Game::GetInstance()->AddState(new BossState()); // bug no boss
				street->Stop();
				for (const auto& buildup : buildups) {
					buildup->Stop();
				}
				for (const auto& combatTaiko : combatTaikos) {
					combatTaiko->Stop();
				}
				combat->Stop();
				combatEnd->Stop();
			}

		}
	}

	if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_o)) {
		for (int i = gameObjects.size() - 1; i >= 0; i--) {
			if (gameObjects[i]->Is<Enemy>()) {
				((Enemy*)gameObjects[i])->remove = true;
			}
		}
	}

	float delta = dt;
	CollectRemoved([this](GameObject* go) {
		if (go->Is<Enemy>()) {
			enemiesCount--;
		}
		if (auto* body = dynamic_cast<PhysicsObject*>(go)) {
			phyWorld.RemovePhysicsObject(body);
		}
	});
	for (auto& gameObject : gameObjects) {
		gameObject->Update(dt);
	}

	phyWorld.UpdateWorld(dt);

	if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_p)) {
		std::cout << player->entity.position.x << " " << player->entity.position.y << " " << player->entity.position.z << " yaw=" << player->GetPlayerRot().z << " cam=" << camera.angleAroundTarget << std::endl;
	}

	glm::vec3 newPos = Maths::BulletToGlm((player->GetWorldRotation().normalized() * 3) + player->GetWorldPosition());
	//        glm::vec3 newPos = transform1.

	glm::vec3 newRot = glm::vec3(player->entity.rotation.x, player->entity.rotation.y, player->entity.rotation.z);

	// third-person camera; the player moves relative to it
	camera.UpdateThirdPerson(dt, player->entity.position, player->GetPlayerRot().z, player->CameraFollowAmount());
	player->SetCameraForward(camera.GroundForward());
	if (player->ConsumeHitConfirm()) {
		camera.Shake(0.18f, 0.5f);
	}

	if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_h)) {
		player->LoseHP(10, btVector3(0, 0, 0));
	}

	UpdateHP();
}

void LevelState::UpdateHP() {
	guiTextures[0].scale = glm::vec2((player->GetHP() <= 0) ? 0 : (float)(player->GetHP()) / (float)(player->GetMaxHP()) * (450.0 / 1280.0), 28.0 / 720.0);
	guiTextures[0].position = glm::vec2(-0.40 - ((450.0 / 1280.0) * (1 - ((float)(player->GetHP()) / (float)(player->GetMaxHP())))), 0.77);
}

void LevelState::InstantiateEnemy(glm::vec3 pos) {
	Enemy* enemy = new Enemy(100, PhysicsShape::BOX, btVector3(0, 0, 0), new Entity(Loader::LoadModel("models/enemy_pet/enemy_pet.dae"), pos, glm::vec3(-90, 0, 0), glm::vec3(1, 1, 1) * 4.0f, "IdleRight", true));
	phyWorld.AddPhysicsObject(enemy, Config::LAYER_ENEMY, Config::LAYER_FLOOR | Config::LAYER_WALL | Config::LAYER_PLAYER | Config::LAYER_PLAYER_ATTACK);
	AddGameObject(enemy);
	Hitbox* enemyHitbox = new Hitbox(btVector3(0, 10, 40), btVector3(0, 0, 0), btVector3(8, 8, 8));
	enemyHitbox->owner = enemy;
	enemyHitbox->dist = 15.0f;

	phyWorld.AddPhysicsObject(enemyHitbox, Config::LAYER_ENEMY_ATTACK, Config::LAYER_PLAYER);
	AddGameObject(enemyHitbox);
}

void LevelState::Render() {
	for (auto& gameObject : gameObjects) {
		gameObject->Render();
	}

	shadowBuffer.Update(player->entity.position, direct.direction, camera.GroundForward()); // shadow area follows the player
	shadowBuffer.RenderSceneOnBuffer();
	shadowBuffer.BindShadowMap();
	fbo->BindFrameBuffer(); // comentar pra rodar no mac

	MasterRenderer::GetInstance().Render(spotLight, pointLights, direct, camera);

	fbo->UnbindFrameBuffer(); // comentar pra rodar no mac
	fbo->ResolveToFbo(*output); // comentar pra rodar no mac
	postProcessing->DoPostProcessing(output->colourTexture); // comentar pra rodar no mac

	guirenderer.Render(guiTextures);
	pauseMenu.Render();
}
