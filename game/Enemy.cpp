/*
 * Enemy.cpp
 */

#include "Enemy.h"

#include <cmath>
#include <cstdlib>

#include "../engine/Loader.h"
#include "../engine/State.h"
#include "CombatContext.h"
#include "Player.h"

int Enemy::attackersNow = 0;

namespace {
const EnemyStats& StatsOf(EnemyKind kind) {
	switch (kind) {
	case EnemyKind::BRUTE:
		return EnemyTuning::BRUTE;
	case EnemyKind::SPITTER:
		return EnemyTuning::SPITTER;
	default:
		return EnemyTuning::GRUNT;
	}
}

float AngleDelta(float from, float to) {
	return std::fmod(std::fmod(to - from, 360.0f) + 540.0f, 360.0f) - 180.0f;
}

float Random01() {
	return (float)rand() / (float)RAND_MAX;
}

constexpr float SPAWN_TIME = 0.7f;
constexpr float DEATH_TIME = 0.8f;
} // namespace

Enemy::Enemy(EnemyKind kind, glm::vec3 position, CombatContext* context)
	: PhysicsObject(100, PhysicsShape::BOX, btVector3(0, 0, 0),
		  new Entity(Loader::LoadModel("models/enemy_pet/enemy_pet.dae"), position, glm::vec3(-90, 0, 0), glm::vec3(StatsOf(kind).scale), "IdleRight", true)),
	  kind(kind), stats(StatsOf(kind)), context(context), hp(StatsOf(kind).hp) {
	GetPhysicsBody()->forceActivationState(DISABLE_DEACTIVATION);
	GetPhysicsBody()->setAngularFactor(btVector3(0, 0, 0)); // never tips over
	GetPhysicsBody()->setFriction(0.0f); // movement sets the velocity
	strafeSign = Random01() < 0.5f ? -1.0f : 1.0f;
	attackCooldown = 0.5f + Random01();
	// face the player from the start
	glm::vec3 to = Maths::BulletToGlm(Player::GetInstance()->GetWorldPosition()) - position;
	yaw = glm::degrees(std::atan2(to.x, to.z));
	Enter(State::SPAWNING);
}

Enemy::~Enemy() {
	ReleaseAttackTurn();
}

bool Enemy::TakeAttackTurn() {
	if (hasAttackTurn) {
		return true;
	}
	if (attackersNow >= EnemyTuning::MAX_ATTACKERS) {
		return false;
	}
	attackersNow++;
	hasAttackTurn = true;
	return true;
}

void Enemy::ReleaseAttackTurn() {
	if (hasAttackTurn) {
		attackersNow = std::max(0, attackersNow - 1);
		hasAttackTurn = false;
	}
}

void Enemy::PlayAnimation(const char* name, bool loops, float speed) {
	if (entity->currentAnimation != name) {
		entity->ChangeAnimation(name, loops, 0.12f);
	}
	entity->playbackSpeed = speed;
}

void Enemy::Enter(State next) {
	state = next;
	stateTime = 0;
	switch (next) {
	case State::SPAWNING:
		PlayAnimation("IdleRight", true, 1.0f);
		break;
	case State::CHASE:
		PlayAnimation("Walk", true, 1.0f);
		break;
	case State::WINDUP:
		PlayAnimation("IdleRight", true, 2.6f); // agitated
		break;
	case State::ATTACK:
		attackLanded = false;
		if (kind == EnemyKind::BRUTE) {
			PlayAnimation("AttackDuplo", false, 0.85f);
		} else if (kind == EnemyKind::SPITTER) {
			PlayAnimation("AttackRight", false, 1.0f);
		} else {
			alternateSwing = !alternateSwing;
			PlayAnimation(alternateSwing ? "AttackLeft" : "AttackRight", false, 1.0f);
		}
		if (stats.lunge > 0) {
			float r = glm::radians(yaw);
			SetHorizontalVelocity(glm::vec3(std::sin(r), 0, std::cos(r)) * stats.lunge);
		}
		break;
	case State::RECOVER:
		ReleaseAttackTurn();
		PlayAnimation("IdleRight", true, 0.6f);
		attackCooldown = (kind == EnemyKind::SPITTER ? 1.6f : 1.0f) + Random01() * 1.2f;
		break;
	case State::HURT:
		ReleaseAttackTurn();
		PlayAnimation("IdleRight", true, 0.4f);
		break;
	case State::DYING:
		ReleaseAttackTurn();
		PlayAnimation("IdleRight", true, 0.2f);
		ToggleContact(false); // the body no longer blocks the player
		break;
	}
}

void Enemy::SetHorizontalVelocity(const glm::vec3& v) {
	btVector3 current = GetVelocity();
	SetVelocity(btVector3(v.x, current.y(), v.z));
}

void Enemy::FaceTowards(const glm::vec3& direction, float dt, float sharpness) {
	if (glm::length(glm::vec2(direction.x, direction.z)) < 1e-3f) {
		return;
	}
	float target = glm::degrees(std::atan2(direction.x, direction.z));
	yaw += AngleDelta(yaw, target) * (1.0f - std::exp(-sharpness * dt));
}

void Enemy::Update(float dt) {
	PhysicsObject::Update(dt); // animation + body -> model
	if (dt <= 0) {
		return;
	}
	stateTime += dt;
	attackCooldown -= dt;
	flash = std::max(0.0f, flash - dt * 5.0f);

	Player* player = Player::GetInstance();
	glm::vec3 me = Maths::BulletToGlm(GetWorldPosition());
	glm::vec3 toPlayer = Maths::BulletToGlm(player->GetWorldPosition()) - me;
	toPlayer.y = 0;
	float distance = glm::length(toPlayer);

	switch (state) {
	case State::SPAWNING: {
		float t = glm::clamp(stateTime / SPAWN_TIME, 0.0f, 1.0f);
		entity->scale = glm::vec3(stats.scale) * (0.2f + 0.8f * t);
		entity->position.y -= (1 - t) * stats.scale * 2.0f; // rises from the ground
		SetHorizontalVelocity(glm::vec3(0));
		if (stateTime >= SPAWN_TIME) {
			entity->scale = glm::vec3(stats.scale);
			Enter(State::CHASE);
		}
		break;
	}
	case State::CHASE:
		UpdateChase(dt, toPlayer, distance);
		break;
	case State::WINDUP:
	case State::ATTACK:
	case State::RECOVER:
		UpdateAttack(dt, toPlayer, distance);
		break;
	case State::HURT: {
		btVector3 v = GetVelocity();
		SetHorizontalVelocity(glm::vec3(v.x(), 0, v.z()) * std::exp(-6.0f * dt));
		if (stateTime > 0.4f) {
			Enter(State::CHASE);
		}
		break;
	}
	case State::DYING: {
		float t = glm::clamp(stateTime / DEATH_TIME, 0.0f, 1.0f);
		SetHorizontalVelocity(glm::vec3(0));
		entity->position.y -= t * t * stats.scale * 3.0f; // sinks into the ground
		entity->scale = glm::vec3(stats.scale) * (1.0f - 0.5f * t);
		if (stateTime >= DEATH_TIME) {
			remove = true;
		}
		break;
	}
	}

	// look: facing + a lean into the windup, and the tints (kind, telegraph, hit flash, death)
	float lean = 0;
	glm::vec4 tint(stats.tint, stats.tintAmount);
	if (state == State::WINDUP) {
		float k = glm::clamp(stateTime / stats.windup, 0.0f, 1.0f);
		float pulse = 0.5f + 0.5f * std::sin(stateTime * 30.0f);
		tint = glm::vec4(1.0f, 0.12f, 0.05f, 0.25f + 0.45f * k * (0.6f + 0.4f * pulse));
		lean = -12.0f * k;
	} else if (state == State::DYING) {
		tint = glm::vec4(0.05f, 0.0f, 0.02f, glm::clamp(stateTime / DEATH_TIME, 0.0f, 1.0f) * 0.9f);
	} else if (state == State::SPAWNING) {
		tint = glm::vec4(0.6f, 0.1f, 0.8f, 0.8f * (1 - stateTime / SPAWN_TIME));
	}
	if (flash > 0) {
		tint = glm::vec4(1, 1, 1, std::min(1.0f, flash));
	}
	entity->tint = tint;
	entity->rotation = glm::vec3(-90 + lean, 0, yaw);
}

void Enemy::UpdateChase(float dt, const glm::vec3& toPlayer, float distance) {
	Player* player = Player::GetInstance();
	if (distance > EnemyTuning::SIGHT_RANGE || player->IsDead()) {
		SetHorizontalVelocity(glm::vec3(0));
		PlayAnimation("IdleRight", true, 1.0f);
		return;
	}
	glm::vec3 dir = distance > 1e-3f ? toPlayer / distance : glm::vec3(0, 0, 1);
	glm::vec3 side(-dir.z, 0, dir.x);

	// keep apart from the others
	glm::vec3 separation(0);
	glm::vec3 me = Maths::BulletToGlm(GetWorldPosition());
	if (::State* s = Game::GetInstance()->GetState()) {
		for (GameObject* go : s->GetGameObjects()) {
			Enemy* other = go->As<Enemy>();
			if (!other || other == this || other->IsDying()) {
				continue;
			}
			glm::vec3 away = me - Maths::BulletToGlm(other->GetWorldPosition());
			away.y = 0;
			float d = glm::length(away);
			if (d > 1e-3f && d < EnemyTuning::SEPARATION + other->stats.scale) {
				separation += away / d * (1.0f - d / (EnemyTuning::SEPARATION + other->stats.scale));
			}
		}
	}

	glm::vec3 desired(0);
	bool wantsAttack = attackCooldown <= 0 && distance <= stats.attackRange;
	if (kind == EnemyKind::SPITTER) {
		// keep at range, strafing; shoot from there
		if (distance < EnemyTuning::SPITTER_KEEP_AWAY) {
			desired = -dir;
		} else if (distance > stats.attackRange * 0.9f) {
			desired = dir;
		}
		desired += side * strafeSign * 0.6f;
	} else if (wantsAttack || distance > stats.attackRange * 1.6f) {
		desired = dir;
	} else {
		// waiting for a turn: circle at a respectful distance
		desired = side * strafeSign * 0.7f + dir * (distance > stats.attackRange * 1.25f ? 0.5f : -0.3f);
	}
	desired += separation * 1.5f;
	if (glm::length(desired) > 1.0f) {
		desired = glm::normalize(desired);
	}
	SetHorizontalVelocity(desired * stats.moveSpeed);
	FaceTowards(dir, dt, 8.0f);
	PlayAnimation(glm::length(desired) > 0.1f ? "Walk" : "IdleRight", true, glm::clamp(stats.moveSpeed / 22.0f, 0.7f, 1.5f));
	if (stateTime > 2.0f && rand() % 200 == 0) {
		strafeSign = -strafeSign;
	}

	if (wantsAttack && TakeAttackTurn()) {
		Enter(State::WINDUP);
	}
}

void Enemy::UpdateAttack(float dt, const glm::vec3& toPlayer, float distance) {
	Player* player = Player::GetInstance();
	glm::vec3 dir = distance > 1e-3f ? toPlayer / distance : glm::vec3(0, 0, 1);

	if (state == State::WINDUP) {
		SetHorizontalVelocity(glm::vec3(0));
		FaceTowards(dir, dt, 10.0f); // tracks the player while telegraphing...
		if (stateTime >= stats.windup) {
			Enter(State::ATTACK);
		}
		return;
	}

	if (state == State::ATTACK) {
		// ...and commits to the direction once the attack starts
		btVector3 v = GetVelocity();
		glm::vec3 h(v.x(), 0, v.z());
		h *= std::exp(-4.0f * dt);
		SetHorizontalVelocity(h);
		float t = entity->NormalizedTime();
		if (kind == EnemyKind::SPITTER) {
			if (!attackLanded && t >= 0.4f) {
				attackLanded = true;
				btVector3 from = GetWorldPosition() + btVector3(0, stats.scale * 1.5f, 0);
				btVector3 target = player->GetWorldPosition() + btVector3(0, 2, 0);
				context->SpawnProjectile(from, (target - from).normalized() * 70.0f, stats.damage, this);
			}
		} else if (!attackLanded && t >= 0.25f && t <= 0.75f) {
			float r = glm::radians(yaw);
			glm::vec3 facing(std::sin(r), 0, std::cos(r));
			if (distance <= stats.reach + stats.scale && glm::dot(facing, dir) > 0.35f) {
				attackLanded = player->LoseHP(stats.damage, GetWorldPosition());
				if (attackLanded) {
					context->ShakeCamera(0.2f, kind == EnemyKind::BRUTE ? 1.2f : 0.6f);
				}
			}
		}
		if (entity->AnimationFinished() || stateTime > 1.5f) {
			Enter(State::RECOVER);
		}
		return;
	}

	// recover: open to counterattacks
	SetHorizontalVelocity(glm::vec3(0));
	if (stateTime >= stats.recover) {
		Enter(State::CHASE);
	}
}

void Enemy::ReceiveDamage(int damage) {
	if (state == State::SPAWNING || state == State::DYING) {
		return;
	}
	hp -= damage;
	flash = 1.0f;
	Player* player = Player::GetInstance();
	btVector3 away = GetWorldPosition() - player->GetWorldPosition();
	away.setY(0);
	away = away.length2() > 1e-6f ? away.normalized() : btVector3(0, 0, 1);

	if (hp <= 0) {
		context->SpawnBurst(Maths::BulletToGlm(GetWorldPosition()), 10);
		context->OnEnemyKilled(this);
		if (Random01() < EnemyTuning::ORB_DROP_CHANCE || kind == EnemyKind::BRUTE) {
			context->SpawnHealingOrb(Maths::BulletToGlm(GetWorldPosition()));
		}
		SetVelocity(away * 30.0f + btVector3(0, 25, 0));
		Enter(State::DYING);
		return;
	}

	const bool armoured = stats.armoured && (state == State::WINDUP || state == State::ATTACK);
	if (!armoured) {
		SetVelocity(away * (kind == EnemyKind::BRUTE ? 12.0f : 30.0f) + btVector3(0, 12, 0));
		Enter(State::HURT);
	}
}
