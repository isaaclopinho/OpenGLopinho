/*
 * Enemy.h
 *
 * The occupiers' soldiers (grunt, brute, spitter): they close in, take turns to attack
 * (at most EnemyTuning::MAX_ATTACKERS at once), glow red before every attack and are
 * open for a moment after it.
 */

#ifndef GAME_ENEMY_H_
#define GAME_ENEMY_H_

#include "../engine/PhysicsObject.h"
#include "Tuning.h"

class CombatContext;

class Enemy : public PhysicsObject {
public:
	Enemy(EnemyKind kind, glm::vec3 position, CombatContext* context);
	~Enemy() override;

	void Update(float dt) override;
	void ReceiveDamage(int damage);
	bool IsDying() const { return state == State::DYING; }
	bool IsTelegraphing() const { return state == State::WINDUP; }
	EnemyKind Kind() const { return kind; }
	const EnemyStats& Stats() const { return stats; }
	int group = -1; // which encounter / arena it belongs to (set by the level)

	// A new level: nobody holds an attack turn
	static void ResetAttackTurns() { attackersNow = 0; }

private:
	enum class State { SPAWNING, CHASE, WINDUP, ATTACK, RECOVER, HURT, DYING };

	void Enter(State next);
	void UpdateChase(float dt, const glm::vec3& toPlayer, float distance);
	void UpdateAttack(float dt, const glm::vec3& toPlayer, float distance);
	void FaceTowards(const glm::vec3& direction, float dt, float sharpness);
	void SetHorizontalVelocity(const glm::vec3& v);
	bool TakeAttackTurn();
	void ReleaseAttackTurn();
	void PlayAnimation(const char* name, bool loops, float speed);

	static int attackersNow;

	EnemyKind kind;
	EnemyStats stats;
	CombatContext* context;
	State state = State::SPAWNING;
	float stateTime = 0;
	int hp;
	float yaw = 0; // degrees, 0 = +Z
	float attackCooldown = 0;
	float strafeSign = 1;
	bool hasAttackTurn = false;
	bool attackLanded = false;
	bool alternateSwing = false;
	float flash = 0; // white flash when hit
};

#endif /* GAME_ENEMY_H_ */
