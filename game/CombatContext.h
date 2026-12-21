/*
 * CombatContext.h
 *
 * What enemies, the boss and projectiles ask of the state they live in: spawning
 * projectiles and effects, reporting kills, the physics world and the player.
 * Implemented by GameplayState.
 */

#ifndef GAME_COMBATCONTEXT_H_
#define GAME_COMBATCONTEXT_H_

#include <btBulletDynamicsCommon.h>
#include <glm/glm.hpp>

#include "Tuning.h"

class PhysicsObject;
class PhysicsWorld;
class Enemy;

class CombatContext {
public:
	virtual ~CombatContext() = default;

	// An orb flying from `from` with `velocity`; shooter: where a strike sends it back
	virtual void SpawnProjectile(btVector3 from, btVector3 velocity, int damage, PhysicsObject* shooter) = 0;
	// Smoke puff (count particles) at a point
	virtual void SpawnBurst(glm::vec3 position, int count) = 0;
	virtual void SpawnHealingOrb(glm::vec3 position) = 0;
	virtual void OnEnemyKilled(Enemy* enemy) = 0;
	virtual void SummonEnemy(EnemyKind kind, glm::vec3 position) = 0;
	virtual void ShakeCamera(float seconds, float strength) = 0;
	virtual PhysicsWorld& World() = 0;
};

#endif /* GAME_COMBATCONTEXT_H_ */
