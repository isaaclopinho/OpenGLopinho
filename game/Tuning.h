/*
 * Tuning.h
 *
 * Gameplay numbers in one place: player, enemies, boss and hazards.
 * World units: the player is ~16 tall, gravity is 98 units/s^2.
 */

#ifndef GAME_TUNING_H_
#define GAME_TUNING_H_

#include <glm/glm.hpp>

namespace PlayerTuning {
constexpr int MAX_HP = 100;
constexpr int SWORD_DAMAGE = 10; // per hit window (a full combo has five)
constexpr int SWORD_DAMAGE_BOSS = 45; // the King only takes it while stunned
constexpr int PLUNGE_DAMAGE = 20;
constexpr float PLUNGE_RADIUS = 24.0f;
constexpr float PLUNGE_MIN_HEIGHT = 5.0f; // above the ground, to start a plunge
constexpr float PLUNGE_SPEED = 160.0f;
constexpr float DODGE_SPEED = 95.0f;
constexpr float DODGE_TIME = 0.22f;
constexpr float DODGE_INVULNERABLE = 0.32f;
constexpr float DODGE_COOLDOWN = 0.45f;
constexpr float HURT_INVULNERABLE = 0.9f;
constexpr float HURT_STAGGER = 0.35f;
} // namespace PlayerTuning

enum class EnemyKind {
	GRUNT, // sword fodder: quick two-hit swipe
	BRUTE, // big, slow, armoured while attacking, heavy lunge
	SPITTER // keeps its distance and spits orbs the player can strike back
};

struct EnemyStats {
	int hp;
	float scale; // model scale (the grunt is 4)
	float moveSpeed;
	float attackRange; // starts an attack from this close
	float reach; // the attack hurts up to this far in front
	float windup; // telegraph before the attack (red glow)
	float recover; // open after the attack
	int damage;
	float lunge; // forward speed of the attack
	bool armoured; // no stagger while winding up / attacking
	glm::vec3 tint; // permanent colour cast (tells the kinds apart)
	float tintAmount;
};

namespace EnemyTuning {
constexpr EnemyStats GRUNT = {30, 4.0f, 26.0f, 22.0f, 20.0f, 0.55f, 0.65f, 10, 55.0f, false, glm::vec3(0), 0.0f};
constexpr EnemyStats BRUTE = {90, 6.0f, 18.0f, 28.0f, 28.0f, 0.95f, 1.1f, 22, 80.0f, true, glm::vec3(0.35f, 0.02f, 0.02f), 0.28f};
constexpr EnemyStats SPITTER = {20, 3.2f, 22.0f, 95.0f, 0.0f, 0.75f, 0.9f, 10, 0.0f, false, glm::vec3(0.3f, 0.05f, 0.45f), 0.3f};
constexpr int MAX_ATTACKERS = 2; // at once: the others circle and wait their turn
constexpr float SPITTER_KEEP_AWAY = 60.0f;
constexpr float SIGHT_RANGE = 150.0f;
constexpr float SEPARATION = 16.0f;
constexpr float ORB_DROP_CHANCE = 0.3f;
} // namespace EnemyTuning

namespace BossTuning {
constexpr int MAX_HP = 1000;
constexpr int REFLECTED_ORB_DAMAGE = 60;
constexpr int ORB_DAMAGE = 12;
constexpr int SLAM_DAMAGE = 25;
constexpr int CHARGE_DAMAGE = 20;
constexpr float SLAM_RADIUS = 38.0f;
constexpr float STUN_TIME = 3.0f;
constexpr float PHASE2_AT = 0.66f; // fraction of the HP
constexpr float PHASE3_AT = 0.33f;
constexpr float ARENA_RADIUS = 150.0f;
} // namespace BossTuning

namespace HazardTuning {
constexpr int PLASMA_DAMAGE = 15;
constexpr int FALL_DAMAGE = 15;
constexpr int ORB_HEAL = 25;
} // namespace HazardTuning

#endif /* GAME_TUNING_H_ */
