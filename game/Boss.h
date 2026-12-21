/*
 * Boss.h
 *
 * The King of the conquerors, on top of the pyramid. Three phases:
 *  1. orb volleys (strike them back at him) and slams onto a red marker: dodge the slam
 *     and he is stunned, the only time the sword cuts him;
 *  2. (two thirds of his health) he calls his guard and fires wider volleys;
 *  3. (one third) enraged: charges across the arena and fires rings of orbs (jump them).
 * Every attack is announced: he glows (orange: orbs, red: slam / charge, violet: summon).
 */

#ifndef GAME_BOSS_H_
#define GAME_BOSS_H_

#include "../engine/PhysicsObject.h"

class CombatContext;
class Hud;

class Boss : public PhysicsObject {
public:
	Boss(glm::vec3 position, CombatContext* context, Hud* hud);
	~Boss() override;

	void Update(float dt) override;
	void Render() override;

	// A reflected orb hit him
	void OnReflectedOrb();
	// The sword reached him: true when it cut (only while stunned)
	bool OnSwordHit();

	int GetHP() const { return hp; }
	int GetMaxHP() const;
	bool IsDefeated() const { return state == State::DEAD; }
	bool IsDying() const { return state == State::DYING || state == State::DEAD; }
	bool IsStunned() const { return state == State::STUNNED; }
	int Phase() const { return phase; }
	// Back to the start of the fight (the player died)
	void Reset();

private:
	enum class State { INTRO, HOVER, VOLLEY_WINDUP, VOLLEY, SLAM_RISE, SLAM_DROP, STUNNED, RECOVER, SUMMON, CHARGE_WINDUP, CHARGE, RING, ROAR, DYING, DEAD };

	void Enter(State next);
	void ChooseAttack();
	void TakeDamage(int amount);
	void MoveTowards(glm::vec3 target, float speed, float dt);
	void FacePlayer(float dt, float sharpness);
	void Fire(glm::vec3 direction, float speed);

	CombatContext* context;
	Hud* hud;
	Entity model;
	Entity marker; // red circle where the slam lands
	State state = State::INTRO;
	float stateTime = 0;
	float time = 0;
	int hp;
	int phase = 1;
	glm::vec3 position, home;
	glm::vec3 target = glm::vec3(0); // slam spot / charge direction
	float yaw = 180;
	float attackDelay = 0;
	int shotsFired = 0;
	int attackCount = 0;
	float flash = 0;
	bool shownStunHint = false;
	bool shownReflectHint = false;
};

#endif /* GAME_BOSS_H_ */
