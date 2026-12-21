/*
 * BossState.h
 *
 * The boss fight.
 *
 * Author: Gabriel Mota Araújo
 */

#ifndef GAME_BOSSSTATE_H_
#define GAME_BOSSSTATE_H_

#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include <btBulletDynamicsCommon.h>
#include <glm/glm.hpp>
#include <glm/gtx/rotate_vector.hpp>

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
#include "PauseMenu.h"
#include "Player.h"

#include <glm/gtx/vector_angle.hpp>
#include "Hitbox.h"
#include "Boss.h"

class BossState : public State {
	// x of the health bar frame, in GUI coordinates
	static constexpr float HP_BAR_X = -0.5f;

	ShadowFrameBuffer shadowBuffer;

	Fbo* fbo;
	PhysicsObject* ground = nullptr;
	Fbo* output;
	PostProcessing* postProcessing;

	std::vector<GUITexture> guiTextures;
	GUIRenderer guirenderer = GUIRenderer();
	PauseMenu pauseMenu;

	std::vector<PointLight> pointLights = {
		PointLight(glm::vec3(-4, 0, 20), 13, glm::vec3(1, 1, 1) * 0.0f, glm::vec3(1, 1, 1) * 0.0f, glm::vec3(1, 1, 1) * 0.0f),
		PointLight(glm::vec3(1, 0, -10), 13, glm::vec3(1, 1, 1) * 0.0f, glm::vec3(1, 1, 1) * 0.0f, glm::vec3(1, 1, 1) * 0.0f),
		PointLight(glm::vec3(0, -1, -10), 13, glm::vec3(1, 1, 1) * 0.0f, glm::vec3(1, 1, 1) * 0.0f, glm::vec3(1, 1, 1) * 0.0f),
		PointLight(glm::vec3(0, -2, 10), 13, glm::vec3(1, 1, 1) * 0.0f, glm::vec3(1, 1, 1) * 0.0f, glm::vec3(1, 1, 1) * 0.0f)};

	glm::vec3 pos = glm::vec3(-2.0, 400.0, -1.0);

	DirectionalLight direct = DirectionalLight(pos, glm::vec3(1, 1, 1) * 0.0f, glm::vec3(1, 1, 1) * 0.6f, glm::vec3(1, 1, 1) * 0.6f);

	Camera camera = Camera();

	SpotLight spotLight = SpotLight(camera.position, glm::vec3(0, 0, -1), 13, glm::cos(glm::radians(12.5f)), glm::cos(glm::radians(17.5f)), glm::vec3(1, 1, 1) * 1.0f, glm::vec3(1, 1, 1) * 1.0f, glm::vec3(1, 1, 1) * 0.0f);

	Player* player;
	std::vector<btRigidBody> rigidBodies;

	std::unique_ptr<AudioSource> bossMusic;

public:
	PhysicsWorld phyWorld;
	Boss* boss;

	BossState();

	~BossState() override;

	void Update(float dt) override;

	void UpdateHP();

	void Shoot();

	void Render() override;
};

#endif /* GAME_BOSSSTATE_H_ */
