/*
 * Enemy.h
 *
 * Street enemy: chases the player and attacks at close range.
 */

#ifndef GAME_ENEMY_H_
#define GAME_ENEMY_H_

#include "../engine/PhysicsObject.h"
#include "../engine/Timer.h"

class Enemy : public PhysicsObject {
	enum EnemyStates {
		IDLE,
		WALKING,
		ATTACKING
	};

	EnemyStates currentState;

public:
	Enemy(float mass, PhysicsShape shape, btVector3 inertia, Entity* e);
	~Enemy();
	void ReceiveDamage(int damage);
	bool PlayerNearby();
	Timer invulnerableTimer;
	Timer walkCooldown;
	Timer attackCooldown;
	Timer attackAnimation;
	void Update(float dt) override;
	int damage = 10;

	glm::vec2 limitX = glm::vec2();
	glm::vec2 limitZ = glm::vec2();

private:
	int health;
};

#endif /* GAME_ENEMY_H_ */
