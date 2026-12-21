/*
 * Boss.h
 *
 * The final boss: moves around the arena and shoots projectiles at the player.
 *
 * Author: Gabriel Mota Araújo
 */

#ifndef GAME_BOSS_H_
#define GAME_BOSS_H_

#include "../engine/PhysicsObject.h"
#include "../engine/Timer.h"

class Boss : public PhysicsObject {
	enum BossStates {
		IDLE,
		ATTACKING
	};

	BossStates currentState;

public:
	Boss(float mass, PhysicsShape shape, btVector3 inertia, Entity* e);
	~Boss();
	void ReceiveDamage(int damage);
	void Update(float dt) override;
	bool atira = false;
	int GetHP();
	int GetMaxHP();

	glm::vec2 limitX = glm::vec2();
	glm::vec2 limitZ = glm::vec2();

	bool dead = false;

private:
	int hp, maxHP;
	Timer shootCooldown;
};

#endif /* GAME_BOSS_H_ */
