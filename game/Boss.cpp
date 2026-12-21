/*
 * Boss.cpp
 */

#include "Boss.h"

#include <cmath>
#include <cstdlib>

#include "../engine/Loader.h"
#include "../engine/MasterRenderer.h"
#include "CombatContext.h"
#include "Hud.h"
#include "Player.h"
#include "Tuning.h"

namespace {
constexpr float HOVER_HEIGHT = 26.0f; // body centre above the floor
constexpr float BODY_HALF_HEIGHT = 20.0f;
constexpr float MODEL_SCALE = 4.0f;

float AngleDelta(float from, float to) {
	return std::fmod(std::fmod(to - from, 360.0f) + 540.0f, 360.0f) - 180.0f;
}
float Random01() {
	return (float)rand() / (float)RAND_MAX;
}
glm::vec3 Flat(glm::vec3 v) {
	return glm::vec3(v.x, 0, v.z);
}
} // namespace

Boss::Boss(glm::vec3 position, CombatContext* context, Hud* hud)
	: PhysicsObject(0, PhysicsShape::BOX, Maths::GlmToBullet(position), btVector3(0, 0, 0), btVector3(12, BODY_HALF_HEIGHT, 12), btVector3(0, 0, 0)),
	  context(context), hud(hud),
	  model(Loader::LoadModel("models/boss/boss.dae"), position, glm::vec3(-90, 0, 180), glm::vec3(MODEL_SCALE), "Main", true),
	  marker(Loader::LoadModel("models/plasma/plasma.dae"), position, glm::vec3(0), glm::vec3(1), "", true),
	  hp(BossTuning::MAX_HP), position(position), home(position) {
	GetPhysicsBody()->forceActivationState(DISABLE_DEACTIVATION);
	Reset();
}

Boss::~Boss() = default;

int Boss::GetMaxHP() const {
	return BossTuning::MAX_HP;
}

void Boss::Reset() {
	hp = BossTuning::MAX_HP;
	phase = 1;
	attackCount = 0;
	position = home + glm::vec3(0, 140, 0); // descends from the sky in the intro
	SetPosition(Maths::GlmToBullet(position));
	Enter(State::INTRO);
}

void Boss::Enter(State next) {
	state = next;
	stateTime = 0;
	shotsFired = 0;
	switch (next) {
	case State::INTRO:
		hud->ShowBanner("banner_king", 3.5f);
		break;
	case State::HOVER:
		attackDelay = (phase == 3 ? 0.6f : phase == 2 ? 1.0f
													  : 1.4f) +
					  Random01() * 0.6f;
		break;
	case State::SLAM_RISE:
		target = Maths::BulletToGlm(Player::GetInstance()->GetWorldPosition());
		break;
	case State::STUNNED:
		context->ShakeCamera(0.4f, 1.8f);
		context->SpawnBurst(Flat(position), 14);
		if (!shownStunHint) {
			hud->ShowHint("hint_stunned", 3.0f);
			shownStunHint = true;
		}
		break;
	case State::CHARGE_WINDUP:
		target = Flat(Maths::BulletToGlm(Player::GetInstance()->GetWorldPosition()) - position);
		target = glm::length(target) > 1e-3f ? glm::normalize(target) : glm::vec3(0, 0, -1);
		break;
	case State::ROAR:
		context->ShakeCamera(1.2f, 1.5f);
		hud->ShowBanner(phase == 2 ? "banner_phase2" : "banner_phase3", 2.5f);
		break;
	case State::DYING:
		hud->ShowBanner("banner_victory", 4.0f);
		context->ShakeCamera(2.5f, 1.2f);
		break;
	default:
		break;
	}
}

void Boss::ChooseAttack() {
	attackCount++;
	if (!shownReflectHint) {
		hud->ShowHint("hint_reflect", 4.0f);
		shownReflectHint = true;
	}
	const float r = Random01();
	if (phase == 1) {
		Enter(attackCount % 3 == 0 || r < 0.3f ? State::SLAM_RISE : State::VOLLEY_WINDUP);
	} else if (phase == 2) {
		if (attackCount % 4 == 0) {
			Enter(State::SUMMON);
		} else {
			Enter(r < 0.45f ? State::SLAM_RISE : State::VOLLEY_WINDUP);
		}
	} else {
		if (attackCount % 5 == 0) {
			Enter(State::SUMMON);
		} else if (r < 0.3f) {
			Enter(State::CHARGE_WINDUP);
		} else if (r < 0.55f) {
			Enter(State::SLAM_RISE);
		} else if (r < 0.75f) {
			Enter(State::RING);
		} else {
			Enter(State::VOLLEY_WINDUP);
		}
	}
}

void Boss::MoveTowards(glm::vec3 to, float speed, float dt) {
	glm::vec3 d = to - position;
	float len = glm::length(d);
	if (len > 1e-3f) {
		position += d / len * std::min(len, speed * dt);
	}
}

void Boss::FacePlayer(float dt, float sharpness) {
	glm::vec3 to = Flat(Maths::BulletToGlm(Player::GetInstance()->GetWorldPosition()) - position);
	if (glm::length(to) > 1e-3f) {
		float want = glm::degrees(std::atan2(to.x, to.z));
		yaw += AngleDelta(yaw, want) * (1 - std::exp(-sharpness * dt));
	}
}

void Boss::Fire(glm::vec3 direction, float speed) {
	glm::vec3 from = position + glm::vec3(0, 6, 0) + Flat(direction) * 16.0f;
	context->SpawnProjectile(Maths::GlmToBullet(from), Maths::GlmToBullet(direction * speed), BossTuning::ORB_DAMAGE, this);
}

void Boss::Update(float dt) {
	time += dt;
	stateTime += dt;
	flash = std::max(0.0f, flash - dt * 4.0f);
	model.Update(dt);
	Player* player = Player::GetInstance();
	const glm::vec3 playerPos = Maths::BulletToGlm(player->GetWorldPosition());
	const glm::vec3 toPlayer = Flat(playerPos - position);
	const float distance = glm::length(toPlayer);
	const glm::vec3 dirToPlayer = distance > 1e-3f ? toPlayer / distance : glm::vec3(0, 0, -1);
	const float groundY = home.y;
	glm::vec4 tint(0);
	float bob = std::sin(time * 2.0f) * 2.0f;
	bool showMarker = false;

	switch (state) {
	case State::INTRO:
		MoveTowards(home, 60.0f, dt);
		FacePlayer(dt, 3.0f);
		if (stateTime > 3.0f) {
			Enter(State::HOVER);
		}
		break;

	case State::HOVER: {
		// keep a fighting distance, drifting sideways around the player
		glm::vec3 side(-dirToPlayer.z, 0, dirToPlayer.x);
		float want = phase == 3 ? 55.0f : 75.0f;
		glm::vec3 goal = playerPos - dirToPlayer * want + side * std::sin(time * 0.7f) * 30.0f;
		goal.y = groundY + HOVER_HEIGHT;
		float r = glm::length(Flat(goal - home));
		if (r > BossTuning::ARENA_RADIUS - 20) {
			goal = home + Flat(goal - home) / r * (BossTuning::ARENA_RADIUS - 20) + glm::vec3(0, HOVER_HEIGHT, 0);
		}
		MoveTowards(goal, phase == 3 ? 40.0f : 28.0f, dt);
		FacePlayer(dt, 4.0f);
		if (stateTime >= attackDelay && !player->IsDead()) {
			ChooseAttack();
		}
		break;
	}

	case State::VOLLEY_WINDUP: {
		FacePlayer(dt, 6.0f);
		float k = std::min(1.0f, stateTime / 0.8f);
		tint = glm::vec4(1.0f, 0.5f, 0.1f, 0.6f * k * (0.7f + 0.3f * std::sin(time * 25)));
		if (stateTime > 0.8f) {
			Enter(State::VOLLEY);
		}
		break;
	}

	case State::VOLLEY: {
		FacePlayer(dt, 6.0f);
		const int shots = phase == 1 ? 3 : phase == 2 ? 5
													  : 6;
		const float interval = phase == 3 ? 0.28f : 0.4f;
		if (shotsFired < shots && stateTime >= shotsFired * interval) {
			glm::vec3 aim = glm::normalize(playerPos + glm::vec3(0, 1, 0) - (position + glm::vec3(0, 6, 0)));
			if (phase >= 2) {
				// a fan: the middle one aimed, the others around it
				float spread = glm::radians(14.0f) * (float)((shotsFired % 3) - 1);
				aim = glm::vec3(aim.x * std::cos(spread) - aim.z * std::sin(spread), aim.y, aim.x * std::sin(spread) + aim.z * std::cos(spread));
			}
			Fire(aim, phase == 3 ? 95.0f : 75.0f);
			shotsFired++;
		}
		tint = glm::vec4(1.0f, 0.5f, 0.1f, 0.3f);
		if (shotsFired >= shots && stateTime > shots * interval + 0.4f) {
			Enter(State::HOVER);
		}
		break;
	}

	case State::SLAM_RISE: {
		// climbs above the player, tracking them, while the marker shows where it will land
		float track = phase == 3 ? 1.6f : 1.2f;
		if (stateTime < track) {
			target = Flat(playerPos) + glm::vec3(0, groundY, 0);
		}
		MoveTowards(target + glm::vec3(0, 70, 0), 140.0f, dt);
		FacePlayer(dt, 5.0f);
		float k = std::min(1.0f, stateTime / (track + 0.4f));
		tint = glm::vec4(1.0f, 0.1f, 0.05f, 0.6f * k * (0.6f + 0.4f * std::sin(time * 30)));
		showMarker = true;
		if (stateTime > track + 0.45f) {
			Enter(State::SLAM_DROP);
		}
		break;
	}

	case State::SLAM_DROP: {
		showMarker = true;
		tint = glm::vec4(1.0f, 0.1f, 0.05f, 0.7f);
		glm::vec3 landing = target + glm::vec3(0, BODY_HALF_HEIGHT, 0);
		MoveTowards(landing, 260.0f, dt);
		if (glm::length(position - landing) < 0.5f) {
			const float d = glm::length(Flat(playerPos - target));
			if (d < BossTuning::SLAM_RADIUS && !player->IsAirborne()) {
				player->LoseHP(BossTuning::SLAM_DAMAGE, Maths::GlmToBullet(target));
			}
			Enter(State::STUNNED);
		}
		break;
	}

	case State::STUNNED: {
		// on the ground, open: flickers pale
		float stun = phase == 3 ? BossTuning::STUN_TIME * 0.75f : BossTuning::STUN_TIME;
		tint = glm::vec4(0.7f, 0.85f, 1.0f, 0.2f + 0.15f * std::sin(time * 12));
		bob = -3.0f;
		if (stateTime > stun) {
			Enter(State::RECOVER);
		}
		break;
	}

	case State::RECOVER:
		MoveTowards(glm::vec3(position.x, groundY + HOVER_HEIGHT, position.z), 30.0f, dt);
		FacePlayer(dt, 3.0f);
		if (stateTime > 0.8f) {
			Enter(State::HOVER);
		}
		break;

	case State::SUMMON: {
		tint = glm::vec4(0.6f, 0.1f, 0.9f, 0.6f * std::min(1.0f, stateTime));
		FacePlayer(dt, 3.0f);
		if (shotsFired == 0 && stateTime > 1.1f) {
			shotsFired = 1;
			glm::vec3 side(-dirToPlayer.z, 0, dirToPlayer.x);
			glm::vec3 base = Flat(position) + glm::vec3(0, groundY + 6, 0);
			context->SummonEnemy(EnemyKind::GRUNT, base + side * 35.0f);
			context->SummonEnemy(phase == 3 ? EnemyKind::SPITTER : EnemyKind::GRUNT, base - side * 35.0f);
			context->ShakeCamera(0.3f, 0.8f);
		}
		if (stateTime > 1.8f) {
			Enter(State::HOVER);
		}
		break;
	}

	case State::CHARGE_WINDUP: {
		// sinks low and glows, turning to the charge direction
		MoveTowards(glm::vec3(position.x, groundY + BODY_HALF_HEIGHT + 2, position.z), 60.0f, dt);
		glm::vec3 to = Flat(playerPos - position);
		if (glm::length(to) > 1e-3f && stateTime < 0.6f) {
			target = glm::normalize(to);
		}
		yaw += AngleDelta(yaw, glm::degrees(std::atan2(target.x, target.z))) * (1 - std::exp(-10 * dt));
		tint = glm::vec4(1.0f, 0.1f, 0.05f, 0.7f * std::min(1.0f, stateTime / 0.9f));
		if (stateTime > 0.9f) {
			Enter(State::CHARGE);
		}
		break;
	}

	case State::CHARGE: {
		position += target * 170.0f * dt;
		tint = glm::vec4(1.0f, 0.2f, 0.1f, 0.5f);
		if (distance < 22.0f) {
			player->LoseHP(BossTuning::CHARGE_DAMAGE, Maths::GlmToBullet(position));
		}
		if (glm::length(Flat(position - home)) > BossTuning::ARENA_RADIUS - 10 || stateTime > 1.4f) {
			context->ShakeCamera(0.3f, 1.0f);
			context->SpawnBurst(Flat(position) + glm::vec3(0, groundY, 0), 8);
			Enter(State::RECOVER);
		}
		break;
	}

	case State::RING: {
		tint = glm::vec4(1.0f, 0.5f, 0.1f, 0.6f * std::min(1.0f, stateTime / 0.7f));
		if (shotsFired == 0 && stateTime > 0.7f) {
			shotsFired = 1;
			// low: the player jumps over the ring (or dodges through it)
			const int count = 14;
			for (int i = 0; i < count; i++) {
				float a = (float)i / count * 6.2831853f + time;
				glm::vec3 dir(std::sin(a), 0, std::cos(a));
				glm::vec3 from = glm::vec3(position.x, groundY + 4, position.z) + dir * 16.0f;
				context->SpawnProjectile(Maths::GlmToBullet(from), Maths::GlmToBullet(dir * 60.0f), BossTuning::ORB_DAMAGE, this);
			}
		}
		if (stateTime > 1.4f) {
			Enter(State::HOVER);
		}
		break;
	}

	case State::ROAR:
		tint = glm::vec4(1.0f, 0.15f, 0.1f, 0.4f + 0.3f * std::sin(time * 20));
		MoveTowards(home + glm::vec3(0, HOVER_HEIGHT + 10, 0), 50.0f, dt);
		FacePlayer(dt, 4.0f);
		if (stateTime > 2.2f) {
			Enter(State::HOVER);
		}
		break;

	case State::DYING: {
		float k = std::min(1.0f, stateTime / 4.0f);
		tint = std::fmod(time, 0.2f) < 0.1f ? glm::vec4(1, 1, 1, 0.8f) : glm::vec4(0.1f, 0.0f, 0.0f, 0.5f + 0.5f * k);
		position.y -= dt * 6.0f;
		if ((int)(stateTime * 6) != (int)((stateTime - dt) * 6)) {
			context->SpawnBurst(position + glm::vec3(rand() % 30 - 15, rand() % 20 - 10, rand() % 30 - 15), 6);
		}
		if (stateTime > 4.0f) {
			Enter(State::DEAD);
		}
		break;
	}

	case State::DEAD:
		break;
	}

	// he never sits on top of the player: low over the floor, the player is pushed out
	if (position.y < groundY + HOVER_HEIGHT + 4 && distance < 20.0f && !player->IsDead()) {
		glm::vec3 out = distance > 1e-3f ? -dirToPlayer : glm::vec3(0, 0, -1);
		glm::vec3 to = Flat(position) + out * 22.0f + glm::vec3(0, playerPos.y, 0);
		player->Teleport(Maths::GlmToBullet(to));
	}

	// keep inside the arena
	glm::vec3 fromHome = Flat(position - home);
	float r = glm::length(fromHome);
	if (r > BossTuning::ARENA_RADIUS) {
		position -= fromHome / r * (r - BossTuning::ARENA_RADIUS);
	}

	SetPosition(Maths::GlmToBullet(position));
	if (flash > 0) {
		tint = glm::vec4(1, 1, 1, std::min(1.0f, flash));
	}
	model.tint = tint;
	model.position = position + glm::vec3(0, bob - BODY_HALF_HEIGHT, 0);
	model.rotation = glm::vec3(-90, 0, yaw);
	// a slight lean towards the movement when charging or slamming
	if (state == State::CHARGE) {
		model.rotation.x += 15;
	}

	marker.visible = showMarker;
	if (showMarker) {
		float k = std::min(1.0f, stateTime / 0.6f);
		marker.position = target + glm::vec3(0, 0.6f, 0);
		marker.scale = glm::vec3(BossTuning::SLAM_RADIUS * k, 0.3f, BossTuning::SLAM_RADIUS * k);
		marker.rotation = glm::vec3(0, time * 40.0f, 0);
		marker.tint = glm::vec4(1.0f, 0.05f, 0.05f, 0.35f + 0.25f * std::sin(time * 18));
	}
	hud->SetBossHealth(state == State::DEAD ? 0.0f : (float)hp / (float)BossTuning::MAX_HP);
}

void Boss::Render() {
	if (state == State::DEAD) {
		return;
	}
	MasterRenderer::GetInstance().ProcessEntity(&model);
	if (marker.visible) {
		MasterRenderer::GetInstance().ProcessEntity(&marker);
	}
}

void Boss::TakeDamage(int amount) {
	if (state == State::INTRO || state == State::ROAR || IsDying()) {
		return;
	}
	hp = std::max(0, hp - amount);
	flash = 1.0f;
	if (hp <= 0) {
		Enter(State::DYING);
		return;
	}
	const float fraction = (float)hp / (float)BossTuning::MAX_HP;
	if (phase == 1 && fraction <= BossTuning::PHASE2_AT) {
		phase = 2;
		Enter(State::ROAR);
	} else if (phase == 2 && fraction <= BossTuning::PHASE3_AT) {
		phase = 3;
		Enter(State::ROAR);
	}
}

void Boss::OnReflectedOrb() {
	TakeDamage(BossTuning::REFLECTED_ORB_DAMAGE);
	context->SpawnBurst(position + glm::vec3(0, 6, 0), 5);
	context->ShakeCamera(0.15f, 0.6f);
}

bool Boss::OnSwordHit() {
	if (state != State::STUNNED) {
		return false;
	}
	TakeDamage(PlayerTuning::SWORD_DAMAGE_BOSS);
	return true;
}
