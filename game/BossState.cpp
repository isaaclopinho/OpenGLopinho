/*
 * BossState.cpp
 */

#include "BossState.h"

#include "Config.h"
#include "MainMenuState.h"
#include "Projectile.h"

BossState::BossState()
	: shadowBuffer(2048, 2048), phyWorld() {
	Game::GetInstance()->BeginLoading();
	MasterRenderer::GetInstance().ResetParticles();
	// Shadows and PostProcessing
	fbo = new Fbo(Game::GetInstance()->width, Game::GetInstance()->height);
	output = new Fbo(Game::GetInstance()->width, Game::GetInstance()->height, 1);
	postProcessing = new PostProcessing();
	postProcessing->Init();
	MasterRenderer::GetInstance().usingShadow = true;
	MasterRenderer::GetInstance().it = 1;

	// Initialize Physics
	// temporary physics ground for testing purposes

	// physics only (the visible floor is the street model above); it pointed at a missing model
	ground = new PhysicsObject(0, PhysicsShape::BOX, btVector3(0, 0, 0), btVector3(0, 0, 0), btVector3(200, 1, 1000), btVector3(0, 0, 0));

	AddGameObject(new StaticObject(Entity(Loader::LoadModel("models/street/street.dae"), glm::vec3(0, 0, 0), glm::vec3(-90, 0, 0), glm::vec3(1500, 1500, 1500), "", true)));

	phyWorld.AddPhysicsObject(ground, Config::LAYER_FLOOR);
	player = Player::GetInstance();
	SDL_SetRelativeMouseMode(SDL_TRUE); // the mouse turns the camera
	player->SetPosition(btVector3(0, 1, 0));
	AddGameObject(player);

	camera.distanceFromTarget = 20;
	camera.pitch = 12;
	camera.vDist = -20;
	camera.angleAroundTarget = 180;
	phyWorld.AddPhysicsObject(player, Config::LAYER_PLAYER, Config::LAYER_FLOOR | Config::LAYER_WALL | Config::LAYER_ENEMY | Config::LAYER_BOSS | Config::LAYER_ENEMY_ATTACK);
	// BOX debugdraw
	Hitbox* playerHitbox = new Hitbox(btVector3(0, 10, 40), btVector3(0, 0, 0), btVector3(5, 8, 5));
	playerHitbox->owner = player;
	phyWorld.AddPhysicsObject(playerHitbox, Config::LAYER_PLAYER_ATTACK, Config::LAYER_ENEMY | Config::LAYER_BOSS);
	AddGameObject(playerHitbox);

	player->limitZ = glm::vec2(-700, 700);
	player->limitX = glm::vec2(-500, 500);

	boss = new Boss(0, PhysicsShape::BOX, btVector3(0, 0, 0), new Entity(Loader::LoadModel("models/boss/boss.dae"), glm::vec3(0, 10, 200), glm::vec3(-90, 0, 0), glm::vec3(1, 1, 1) * 32.0f, "Main", true));
	boss->entity->scale /= 8;
	phyWorld.AddPhysicsObject(boss, Config::LAYER_BOSS, Config::LAYER_FLOOR | Config::LAYER_WALL | Config::LAYER_PLAYER | Config::LAYER_PLAYER_ATTACK | Config::LAYER_ENEMY);

	AddGameObject(boss);

	// HUD

	GLuint healthBar = Loader::LoadTexture("img/hud/health_bar.png");
	guiTextures.emplace_back(GUITexture(healthBar, glm::vec2(-0.40, 0.77), glm::vec2(450.0 / 1280.0, 28.0 / 720.0)));

	GLuint playerFrame = Loader::LoadTexture("img/hud/player_frame.png");
	guiTextures.emplace_back(GUITexture(playerFrame, glm::vec2(HP_BAR_X, 0.77), glm::vec2(620.0 / 1280.0, 168.0 / 720.0)));

	GLuint bossHealthBar = Loader::LoadTexture("img/hud/boss_health_bar.png");
	guiTextures.emplace_back(GUITexture(bossHealthBar, glm::vec2(0, -0.88), glm::vec2(682.0 / 1280.0, 26.0 / 720.0)));

	GLuint bossFrame = Loader::LoadTexture("img/hud/boss_frame.png");
	guiTextures.emplace_back(GUITexture(bossFrame, glm::vec2(0, -0.88), glm::vec2(720.0 / 1280.0, 48.0 / 720.0)));

	bossMusic = std::make_unique<AudioSource>("music/boss.wav", true, false);
	bossMusic->Play();
	Game::GetInstance()->EndLoading();
}

BossState::~BossState() {
	phyWorld.RemovePhysicsObject(player);
	phyWorld.RemovePhysicsObject(ground);
	delete ground;
	fbo->CleanUp();
	output->CleanUp();
	postProcessing->CleanUp();
	delete fbo;
	delete output;
	delete postProcessing;
}

void BossState::Update(float dt) {
	if (pauseMenu.Update()) {
		return;
	}
	float delta = dt;
	CollectRemoved([this](GameObject* go) {
		if (auto* body = dynamic_cast<PhysicsObject*>(go)) {
			phyWorld.RemovePhysicsObject(body);
		}
	});
	for (auto& gameObject : gameObjects) {
		gameObject->Update(dt);
	}

	if (boss->dead) {
		bossMusic->Stop();
		VideoPlayer::Playfile("videos/ending.ogv", Game::GetInstance()->window, Game::GetInstance()->renderer);
		Game::GetInstance()->AddState(new MainMenuState()); // back to the menu (it used to quit)
		return;
	}

	phyWorld.UpdateWorld(dt);

	if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_m)) {
		Shoot();
	}

	if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_o)) {
		boss->ReceiveDamage(10000);
	}

	if (boss->atira) {
		Shoot();
	}

	if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_v)) {
		camera.EnableShake();
	}
	if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_b)) {
		camera.DisableShake();
	}

	if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_p)) {
		std::cout << player->entity.position.x << " " << player->entity.position.y << " " << player->entity.position.z << std::endl;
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

void BossState::UpdateHP() {
	guiTextures[0].scale = glm::vec2((player->GetHP() <= 0) ? 0 : (float)(player->GetHP()) / (float)(player->GetMaxHP()) * (450.0 / 1280.0), 28.0 / 720.0);
	guiTextures[0].position = glm::vec2(-0.40 - ((450.0 / 1280.0) * (1 - ((float)(player->GetHP()) / (float)(player->GetMaxHP())))), 0.77);

	guiTextures[2].scale = glm::vec2((boss->GetHP() <= 0) ? 0 : (float)(boss->GetHP()) / (float)(boss->GetMaxHP()) * (682.0 / 1280.0), 26.0 / 720.0);
	guiTextures[2].position = glm::vec2(((682.0 / 1280.0) * (1 - ((float)(boss->GetHP()) / (float)(boss->GetMaxHP())))), -0.88);
}

void BossState::Shoot() {
	btVector3 ownerPos = boss->GetWorldPosition();
	ownerPos.setY(ownerPos.getY() + 20);
	ownerPos.setZ(ownerPos.getZ() - 5);

	Projectile* projectile = new Projectile(new Entity(Loader::LoadModel("models/cube/cube.dae"), Maths::BulletToGlm(Maths::GlmToBullet(boss->GetForwardVector()) * 40.0f + ownerPos), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1) * 5.0f, "", true));
	phyWorld.AddPhysicsObject(projectile, Config::LAYER_ENEMY, Config::LAYER_FLOOR | Config::LAYER_WALL | Config::LAYER_PLAYER | Config::LAYER_PLAYER_ATTACK | Config::LAYER_BOSS);
	AddGameObject(projectile);
	projectile->ToggleContact(false);
	projectile->ToggleGravity(false);
	projectile->ApplyForce((player->GetWorldPosition() - ownerPos).normalized() * 1000.0f);
}

void BossState::Render() {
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
