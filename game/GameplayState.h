/*
 * GameplayState.h
 *
 * Base of the playable states (the level and the boss fight): physics, the third-person
 * camera, the render pipeline (shadows, scene, post-processing), the HUD and pause menu,
 * dying and rising again at the last shrine, falls and hazards, and the services enemies
 * use (projectiles, effects, healing orbs). The derived state builds its stage and adds its
 * rules in UpdateGameplay.
 */

#ifndef GAME_GAMEPLAYSTATE_H_
#define GAME_GAMEPLAYSTATE_H_

#include <memory>
#include <set>
#include <string>
#include <vector>

#include "../engine/Camera.h"
#include "../engine/Fbo.h"
#include "../engine/Light.h"
#include "../engine/ParticleSystem.h"
#include "../engine/ParticleTexture.h"
#include "../engine/PhysicsWorld.h"
#include "../engine/PostProcessing.h"
#include "../engine/ShadowFrameBuffer.h"
#include "../engine/State.h"
#include "CombatContext.h"
#include "Hud.h"
#include "PauseMenu.h"
#include "Tuning.h"

class Player;
class Hitbox;
class Prop;
class Shrine;

class GameplayState : public State, public CombatContext {
public:
	~GameplayState() override;

	void Update(float dt) final;
	void Render() final;

	// CombatContext
	void SpawnProjectile(btVector3 from, btVector3 velocity, int damage, PhysicsObject* shooter) override;
	void SpawnBurst(glm::vec3 position, int count) override;
	void SpawnHealingOrb(glm::vec3 position) override;
	void OnEnemyKilled(Enemy* enemy) override {}
	void SummonEnemy(EnemyKind kind, glm::vec3 position) override { SpawnEnemy(kind, position); }
	void ShakeCamera(float seconds, float strength) override;
	PhysicsWorld& World() override { return world; }

protected:
	// sky: folder of img/skybox/; fog: rgb colour + density
	GameplayState(const std::string& sky, glm::vec4 fog);
	// Call at the end of the derived constructor (closes the loading screen)
	void FinishLoading();

	// The derived state's rules, after the objects and physics updated
	virtual void UpdateGameplay(float dt) = 0;
	// The player rose again at the last shrine (after dying)
	virtual void OnPlayerRespawn() {}

	// Stage building
	Prop* AddProp(const std::string& model, glm::vec3 centre, glm::vec3 halfExtents, int layer);
	Prop* AddHazard(glm::vec3 centre, glm::vec3 halfExtents);
	void AddDecoration(const std::string& model, glm::vec3 centre, glm::vec3 halfExtents, glm::vec4 tint = glm::vec4(0), float pulse = 0);
	void AddTorii(glm::vec3 base, float halfWidth, float height);
	Shrine* AddShrine(glm::vec3 position);
	Enemy* SpawnEnemy(EnemyKind kind, glm::vec3 position);
	// Physics body + game object: the state owns both
	void AddBody(PhysicsObject* object, int layer, int mask);
	void AddLight(glm::vec3 position, glm::vec3 colour, float range);

	void SetRespawnPoint(glm::vec3 point) { respawnPoint = point; }
	// Lights shrines the player walks past (and moves the respawn point there)
	void UpdateShrines();
	int LivingEnemies() const;

	PhysicsWorld world;
	Camera camera;
	Player* player;
	Hud hud;
	DirectionalLight sun;
	SpotLight spot;
	std::vector<PointLight> lights;
	std::vector<Shrine*> shrines;
	float killHeight = -60; // below this the player fell off the stage
	float time = 0;
	float stateFade = 0; // the derived state's own fade to black (leaving the stage)

private:
	void UpdateDeath(float dt);
	void UpdateHazards(float dt);

	Hitbox* swordBox;
	ShadowFrameBuffer shadowBuffer;
	std::unique_ptr<Fbo> fbo, output;
	std::unique_ptr<PostProcessing> postProcessing;
	PauseMenu pauseMenu;
	std::unique_ptr<ParticleTexture> smokeTexture;
	std::unique_ptr<ParticleSystem> smoke;
	std::set<PhysicsObject*> hazards;

	glm::vec3 respawnPoint = glm::vec3(0, 8, 0);
	glm::vec3 lastSafe = glm::vec3(0, 8, 0);
	float safeTimer = 0;
	float deathTimer = -1; // >= 0 while the death sequence plays
	float fade = 0;
	float hazardFade = 0;
};

#endif /* GAME_GAMEPLAYSTATE_H_ */
