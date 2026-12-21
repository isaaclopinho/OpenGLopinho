/*
 * LevelState.h
 *
 * The street level: waves of enemies, then the way to the boss.
 */

#ifndef GAME_LEVELSTATE_H_
#define GAME_LEVELSTATE_H_

#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include <btBulletDynamicsCommon.h>
#include <glm/glm.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>

#include "../engine/Fbo.h"
#include "../engine/Game.h"
#include "../engine/GameObject.h"
#include "../engine/GUIRenderer.h"
#include "../engine/GUITexture.h"
#include "../engine/InputManager.h"
#include "../engine/Light.h"
#include "../engine/Loader.h"
#include "../engine/MasterRenderer.h"
#include "../engine/Mesh.h"
#include "../engine/ParticleSystem.h"
#include "../engine/PhysicsObject.h"
#include "../engine/PhysicsWorld.h"
#include "../engine/PostProcessing.h"
#include "../engine/Renderer.h"
#include "../engine/ShadowFrameBuffer.h"
#include "../engine/State.h"
#include "../engine/StaticObject.h"
#include "../engine/VideoPlayer.h"
#include "BossState.h"
#include "Enemy.h"
#include "Hitbox.h"
#include "PauseMenu.h"
#include "Player.h"

class LevelState : public State {
	// x of the health bar frame, in GUI coordinates
	static constexpr float HP_BAR_X = -0.5f;

	float h = 10;

	std::vector<glm::vec3> enemyPositions = {
		glm::vec3(20, h, -100),

		glm::vec3(0, h, 0),
		glm::vec3(-30, h, 20),

		glm::vec3(26, h, 160),
		glm::vec3(-34, h, 280),

		glm::vec3(30, h, 360),
		glm::vec3(0, h, 420),
		glm::vec3(-30, h, 520),
	};

	int enemiesCount = enemyPositions.size();
	bool portal = false;

	float dangerDistance = 0;

	ShadowFrameBuffer shadowBuffer;

	Fbo* fbo;
	Fbo* output;
	PostProcessing* postProcessing;

	std::vector<GUITexture> guiTextures;
	GUIRenderer guirenderer = GUIRenderer();
	PauseMenu pauseMenu;

	std::vector<PointLight> pointLights;

	ParticleSystem* ps;
	ParticleTexture* smokeTexture = nullptr;

	glm::vec3 pos = glm::vec3(-2.0, 400.0, -1.0);

	DirectionalLight direct = DirectionalLight(pos, glm::vec3(1, 1, 1) * 0.4f, glm::vec3(1, 1, 1) * 0.4f, glm::vec3(1, 1, 1) * 0.4f);

	Camera camera = Camera();

	SpotLight spotLight = SpotLight(camera.position, glm::vec3(0, 0, -1), 13, glm::cos(glm::radians(12.5f)), glm::cos(glm::radians(17.5f)), glm::vec3(1, 1, 1) * 1.0f, glm::vec3(1, 1, 1) * 1.0f, glm::vec3(1, 1, 1) * 0.0f);

	Player* player;
	std::vector<btRigidBody> rigidBodies;

	PhysicsObject* ground;

	std::string musics[2] = {
		"music/street.wav",
	};

	std::unique_ptr<AudioSource> street;
	std::unique_ptr<AudioSource> buildups[6];
	std::unique_ptr<AudioSource> combatTaikos[5];
	std::unique_ptr<AudioSource> combat;
	std::unique_ptr<AudioSource> combatEnd;
	bool firstUpdate;
	bool enteredCombat, killedEveryone;
	float buildupCompassTimer;
	float attackTaikoCompassTimer;
	int currentTaiko;

public:
	PhysicsWorld phyWorld;

	LevelState();
	~LevelState() override;

	void Update(float dt) override;

	void UpdateHP();

	void InstantiateEnemy(glm::vec3 pos);

	void Render() override;
};

#endif /* GAME_LEVELSTATE_H_ */
