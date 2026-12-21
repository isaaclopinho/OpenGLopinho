/*
 * Player.cpp
 */

#include "Player.h"

#include <cmath>

#include <glm/gtx/rotate_vector.hpp>

#include "../engine/State.h"
#include "Boss.h"
#include "Config.h"
#include "Enemy.h"
#include "Hitbox.h"
#include "Projectile.h"
#include "Props.h"
#include "Tuning.h"

Player* Player::instance = nullptr;

namespace {
// angle difference in degrees, wrapped to [-180, 180)
float AngleDelta(float from, float to) {
	return std::fmod(std::fmod(to - from, 360.0f) + 540.0f, 360.0f) - 180.0f;
}
// facing (degrees) of a direction on the ground plane; forward is rotate((0,0,1), yaw)
float YawOf(glm::vec3 dir) {
	return glm::degrees(std::atan2(dir.x, dir.z));
}
glm::vec3 MoveTowards(glm::vec3 current, glm::vec3 target, float maxDelta) {
	glm::vec3 d = target - current;
	float len = glm::length(d);
	return (len <= maxDelta || len < 1e-5f) ? target : current + d / len * maxDelta;
}

// One step of the sword combo: its animation and the parts of it (normalized time)
// where the swords swing fast enough to hit, measured from the animation data
struct AttackStep {
	const char* animation;
	float playbackSpeed;
	float lunge; // forward speed added when the step starts
	float comboFrom; // a buffered attack press continues the combo from here on
	float endAt; // back to locomotion from here on (if nothing was buffered)
	std::vector<glm::vec2> hitWindows;
};
const AttackStep ATTACK_STEPS[2] = {
	{"AtackDouble", 2.0f, 16.0f, 0.84f, 0.95f, {{0.00f, 0.15f}, {0.47f, 0.60f}, {0.68f, 0.82f}}},
	{"AtackDouble_Step.L", 2.0f, 30.0f, 0.84f, 0.95f, {{0.10f, 0.34f}, {0.68f, 0.83f}}},
};
} // namespace

Player::Player()
	: entity(Loader::LoadModel("models/player/player.dae"), playerPos, playerRot, glm::vec3(1, 1, 1), "Idle", true),
	  PhysicsObject(100, PhysicsShape::BOX, btVector3(0, 1, -700), btVector3(-90, 0, 0), btVector3(4, 6, 4), btVector3(), &entity),
	  invulnerableTimer(PlayerTuning::HURT_INVULNERABLE), knockback(PlayerTuning::HURT_STAGGER) {
	GetPhysicsBody()->setFriction(0.0f); // movement sets the velocity; friction would only fight it
	GetPhysicsBody()->setAngularFactor(btVector3(0, 0, 0));
	GetPhysicsBody()->forceActivationState(DISABLE_DEACTIVATION);
	maxHP = hp = PlayerTuning::MAX_HP;
	// the entity is a member, and the player is a singleton that lives across states
	ownsEntity = false;
	ownedByState = false;

	for (int i = 0; i < 10; ++i) {
		char file[100];
		sprintf(file, "sounds/player_scream_%d.wav", i + 1);
		attackScreams[i] = std::make_unique<AudioSource>(file, false, false);
	}
	for (int i = 0; i < 6; ++i) {
		char file[100];
		sprintf(file, "sounds/sword_%d.wav", i + 1);
		swordSounds[i] = std::make_unique<AudioSource>(file, false, true);
	}
}

Player::~Player() = default;

// Ground: a short ray down from the body (touching the side of a crate must not count)
void Player::ProbeGround(float dt) {
	ground = nullptr;
	heightAboveGround = 1000;
	if (world == nullptr) {
		return;
	}
	const btVector3 centre = GetWorldPosition();
	const float halfHeight = 6.0f;
	RayHit best;
	bool found = false;
	// centre and four corners of the feet, so ledges hold the player up to its edge
	const btVector3 offsets[5] = {btVector3(0, 0, 0), btVector3(3, 0, 3), btVector3(-3, 0, 3), btVector3(3, 0, -3), btVector3(-3, 0, -3)};
	for (const btVector3& o : offsets) {
		RayHit hit;
		if (world->Raycast(centre + o, centre + o - btVector3(0, 200, 0), Config::LAYER_FLOOR | Config::LAYER_WALL, hit, this)) {
			if (!found || hit.fraction < best.fraction) {
				best = hit;
				found = true;
			}
		}
	}
	if (!found) {
		return;
	}
	heightAboveGround = (centre.y() - best.point.y()) - halfHeight;
	const bool rising = jumping && GetVelocity().getY() > 0.5f;
	if (heightAboveGround < 0.9f && !rising) {
		timeSinceGrounded = 0;
		jumping = false;
		ground = best.object;
		// carried by moving platforms
		if (auto* platform = ground ? ground->As<MovingPlatform>() : nullptr) {
			btVector3 delta = platform->FrameDelta();
			if (delta.length2() > 0) {
				Translate(delta);
			}
		}
	}
}

void Player::Update(float dt) {
	if (dt <= 0) {
		return;
	}

	timeSinceGrounded += dt;
	timeSinceHurt += dt;
	invulnerableTimer.Update(dt);
	knockback.Update(dt);
	dodgeCooldown -= dt;
	dodgeGrace -= dt;
	plungeRecover -= dt;

	ProbeGround(dt);
	if (dead) {
		UpdateDeath(dt);
	} else {
		ReadInput(dt);
		if (plunging) {
			UpdatePlunge(dt);
		} else {
			UpdateDodge(dt);
			if (dodgeTime <= 0) {
				UpdateAttack(dt);
				UpdateMovement(dt);
				UpdateAnimation(dt);
			}
		}
	}

	entity.position = Maths::BulletToGlm(GetInterpolatedPosition()); // smooth between physics steps
	entity.position.y -= 7.5; // box centre to feet
	entity.rotation = playerRot;
	if (dodgeTime > 0) {
		entity.rotation.x += 18.0f; // leans into the dodge
	}
	entity.Update(dt);

	// red flash when hurt, then a flicker while invulnerable
	float flash = std::max(0.0f, 1.0f - timeSinceHurt / 0.15f);
	if (flash > 0) {
		entity.tint = glm::vec4(1.0f, 0.1f, 0.05f, 0.7f * flash);
	} else if (invulnerableTimer.IsInCooldown() && !dead && std::fmod(timeSinceHurt, 0.16f) < 0.08f) {
		entity.tint = glm::vec4(1.0f, 1.0f, 1.0f, 0.25f);
	} else if (dodgeTime > 0) {
		entity.tint = glm::vec4(0.6f, 0.8f, 1.0f, 0.25f);
	} else {
		entity.tint = glm::vec4(0);
	}

	if (limitZ != glm::vec2(0, 0) && limitX != glm::vec2(0, 0)) {
		btVector3 p = GetWorldPosition();
		btVector3 clamped(glm::clamp(p.x(), limitX.x, limitX.y), p.y(), glm::clamp(p.z(), limitZ.x, limitZ.y));
		if (clamped != p) {
			SetPosition(clamped);
		}
	}
}

void Player::Render() {
	MasterRenderer::GetInstance().ProcessEntity(&entity);
}

void Player::ReadInput(float dt) {
	InputManager& in = InputManager::GetInstance();

	glm::vec2 keys(0);
	if (in.IsKeyDown(SDLK_w)) {
		keys.y += 1;
	}
	if (in.IsKeyDown(SDLK_s)) {
		keys.y -= 1;
	}
	if (in.IsKeyDown(SDLK_d)) {
		keys.x += 1;
	}
	if (in.IsKeyDown(SDLK_a)) {
		keys.x -= 1;
	}
	if (glm::length(keys) > 1) {
		keys = glm::normalize(keys);
	}

	// left stick with a radial dead zone, rescaled so it starts from 0 past the dead zone
	glm::vec2 stick(in.ControllerAxisValue(X360_LEFTSTICK_X), -in.ControllerAxisValue(X360_LEFTSTICK_Y));
	const float deadZone = 0.2f, stickLen = glm::length(stick);
	stick = stickLen < deadZone ? glm::vec2(0) : stick / stickLen * std::min(1.0f, (stickLen - deadZone) / (1 - deadZone));

	moveInput = glm::length(keys) > glm::length(stick) ? keys : stick;

	sprintHeld = in.IsKeyDown(SDLK_LSHIFT) || in.IsKeyDown(SDLK_RSHIFT) || in.IsControllerButtonDown(X360_LB) || in.IsControllerButtonDown(X360_LS);
	jumpHeld = in.IsKeyDown(SDLK_SPACE) || in.IsControllerButtonDown(X360_A);
	if (in.KeyPress(SDLK_SPACE) || in.ControllerButtonPress(X360_A)) {
		jumpBuffer = jumpBufferTime;
	} else {
		jumpBuffer = std::max(0.0f, jumpBuffer - dt);
	}

	attackPressed = in.KeyPress(SDLK_k) || in.KeyPress(SDLK_j) || in.MousePress(SDL_BUTTON_LEFT) || in.ControllerButtonPress(X360_X);
	dodgePressed = in.KeyPress(SDLK_l) || in.MousePress(SDL_BUTTON_RIGHT) || in.ControllerButtonPress(X360_B);
}

float Player::MoveAmount() const {
	return glm::clamp(glm::length(horizontalVelocity) / runSpeed, 0.0f, 1.0f);
}

void Player::UpdateMovement(float dt) {
	// knockback and dash move the body with an impulse: let it play out
	const bool externalMotion = knockback.IsInCooldown();

	// camera-relative direction on the ground
	glm::vec3 camForward = glm::normalize(glm::vec3(cameraForward.x, 0, cameraForward.z));
	glm::vec3 camRight(-camForward.z, 0, camForward.x);
	glm::vec3 moveDir = camForward * moveInput.y + camRight * moveInput.x;
	const float inputAmount = std::min(1.0f, glm::length(moveDir));
	if (inputAmount > 1e-3f) {
		moveDir /= glm::length(moveDir);
	}

	// target speed: analog amount picks walk..run; Shift sprints
	float maxSpeed = sprintHeld ? sprintSpeed : runSpeed;
	float targetSpeed = inputAmount < 0.55f ? walkSpeed * (inputAmount / 0.55f) : maxSpeed * inputAmount;

	btVector3 v = GetVelocity();
	horizontalVelocity = glm::vec3(v.x(), 0, v.z());

	if (attackIndex != 0) {
		// committed to the swing: only the lunge (and a little drift) moves the player
		targetSpeed = std::min(targetSpeed, 4.0f);
		lungeVelocity *= std::exp(-7.0f * dt);
	} else {
		lungeVelocity = glm::vec3(0);
	}

	if (!externalMotion) {
		glm::vec3 target = moveDir * targetSpeed;
		float accel = Grounded() ? (targetSpeed > 0.1f ? groundAcceleration : groundDeceleration) : airAcceleration;
		glm::vec3 steered = MoveTowards(horizontalVelocity - lungeVelocity, target, accel * dt);
		horizontalVelocity = steered + lungeVelocity;

		// face where we move (turning is limited while attacking)
		const bool canTurn = attackIndex == 0 || entity.NormalizedTime() < 0.1f;
		if (canTurn && inputAmount > 0.1f) {
			float t = 1.0f - std::exp(-turnSharpness * dt);
			playerRot.z += AngleDelta(playerRot.z, YawOf(moveDir)) * t;
			playerRot.z = std::fmod(playerRot.z, 360.0f);
		}
	}

	// jump: buffered press + coyote time
	float vy = v.y();
	if (jumpBuffer > 0 && Grounded() && attackIndex == 0 && !externalMotion && plungeRecover <= 0) {
		vy = std::sqrt(2.0f * 98.0f * jumpHeight);
		jumping = true;
		jumpTime = 0;
		jumpBuffer = 0;
		timeSinceGrounded = coyoteTime; // no second jump from the same ground contact
	}
	// better-feeling gravity: faster fall, shorter hop when the button is released early
	jumpTime += dt;
	if (vy < 0) {
		vy -= 98.0f * (fallGravityMultiplier - 1.0f) * dt;
	} else if (vy > 0 && !jumpHeld && jumping && jumpTime > minJumpHoldTime) {
		vy -= 98.0f * (lowJumpGravityMultiplier - 1.0f) * dt;
	}

	if (!externalMotion) {
		SetVelocity(btVector3(horizontalVelocity.x, vy, horizontalVelocity.z));
	} else {
		SetVelocity(btVector3(v.x(), vy, v.z()));
	}
}

void Player::StartAttack(int index) {
	const AttackStep& step = ATTACK_STEPS[index - 1];
	attackIndex = index;
	attackQueued = false;
	attackActive = false;
	attackWindow = -1;
	hitTargets.clear();

	// aim: snap towards the nearest enemy in front, else towards the stick / keys
	FaceNearestTarget();
	lungeVelocity = getForwardVector() * step.lunge;

	SetAnimation(step.animation, false, 0.06f);
	entity.playbackSpeed = step.playbackSpeed;
	if (rand() % 3 == 0) {
		attackScreams[rand() % 10]->Play();
	}
}

void Player::FaceNearestTarget() {
	glm::vec3 me = Maths::BulletToGlm(GetWorldPosition());
	glm::vec3 forward = getForwardVector();
	// with a direction held, aim around it; otherwise around where the player faces
	glm::vec3 camForward = glm::normalize(glm::vec3(cameraForward.x, 0, cameraForward.z));
	glm::vec3 inputDir = camForward * moveInput.y + glm::vec3(-camForward.z, 0, camForward.x) * moveInput.x;
	if (glm::length(inputDir) > 0.1f) {
		forward = glm::normalize(inputDir);
	}

	const float range = 30.0f, cosHalfAngle = std::cos(glm::radians(75.0f));
	PhysicsObject* best = nullptr;
	float bestScore = 1e9f;
	if (State* state = Game::GetInstance()->GetState()) {
		for (GameObject* go : state->GetGameObjects()) {
			auto* obj = dynamic_cast<PhysicsObject*>(go);
			if (!obj || obj->Remove() || !(obj->Is<Enemy>() || obj->Is<Boss>())) {
				continue;
			}
			glm::vec3 to = Maths::BulletToGlm(obj->GetWorldPosition()) - me;
			to.y = 0;
			float dist = glm::length(to);
			if (dist < 1e-3f || dist > range || glm::dot(to / dist, forward) < cosHalfAngle) {
				continue;
			}
			float score = dist * (2.0f - glm::dot(to / dist, forward)); // prefer close and centred
			if (score < bestScore) {
				bestScore = score;
				best = obj;
			}
		}
	}
	glm::vec3 aim = forward;
	if (best) {
		aim = Maths::BulletToGlm(best->GetWorldPosition()) - me;
		aim.y = 0;
	}
	if (glm::length(aim) > 1e-3f) {
		playerRot.z = YawOf(aim);
	}
	entity.rotation = playerRot;
}

void Player::UpdateAttack(float dt) {
	if (knockback.IsInCooldown() && attackIndex != 0) {
		attackIndex = 0; // getting hit interrupts the swing
		attackActive = false;
	}

	if (attackPressed && !Grounded() && heightAboveGround > PlayerTuning::PLUNGE_MIN_HEIGHT && attackIndex == 0) {
		StartPlunge();
		return;
	}
	if (attackPressed && plungeRecover <= 0) {
		if (attackIndex == 0) {
			StartAttack(1);
		} else {
			attackQueued = true; // buffered: continues the combo when the swing allows it
		}
	}
	if (attackIndex == 0) {
		return;
	}

	const AttackStep& step = ATTACK_STEPS[attackIndex - 1];
	const float t = entity.NormalizedTime();

	// hit windows: each one can hit every target once
	int window = -1;
	for (size_t i = 0; i < step.hitWindows.size(); i++) {
		if (t >= step.hitWindows[i].x && t <= step.hitWindows[i].y) {
			window = (int)i;
		}
	}
	if (window != attackWindow && window >= 0) {
		hitTargets.clear();
		swordSounds[rand() % 6]->Play();
	}
	attackWindow = window;
	attackActive = window >= 0;

	if (attackQueued && t >= step.comboFrom) {
		StartAttack(attackIndex == 1 ? 2 : 1);
	} else if (t >= step.endAt || entity.AnimationFinished()) {
		attackIndex = 0;
		attackActive = false;
		attackQueued = false;
	}
}

void Player::OnAttackOverlap(PhysicsObject* target) {
	if (!attackActive || target == nullptr || target->Remove() || !hitTargets.insert(target).second) {
		return;
	}

	if (auto* enemy = target->As<Enemy>()) {
		if (enemy->IsDying()) {
			return;
		}
		enemy->ReceiveDamage(PlayerTuning::SWORD_DAMAGE);
	} else if (auto* boss = target->As<Boss>()) {
		if (!boss->OnSwordHit()) {
			return; // glances off: only a stunned King can be cut
		}
	} else {
		return;
	}

	// impact feedback
	Game::GetInstance()->HitStop(0.06f);
	hitConfirm = true;
}

void Player::ResetForNewLevel(btVector3 spawn) {
	hp = maxHP;
	SetPosition(spawn);
	SetVelocity(btVector3(0, 0, 0));
	horizontalVelocity = lungeVelocity = glm::vec3(0);
	playerRot.z = 0;
	attackIndex = 0;
	attackActive = attackQueued = false;
	hitTargets.clear();
	jumping = false;
	jumpBuffer = 0;
	locomotion = "Idle";
	entity.ChangeAnimation("Idle", true);
	limitX = limitZ = glm::vec2(0);
	dead = false;
	deathTime = 0;
	playerRot.x = -90;
	plunging = false;
	plungeRecover = 0;
	dodgeTime = 0;
	dodgeGrace = 0;
	timeSinceHurt = 10;
	knockback.SetCooldown(PlayerTuning::HURT_STAGGER);
	invulnerableTimer.SetCooldown(PlayerTuning::HURT_INVULNERABLE);
	invulnerableTimer.Reset();
	entity.tint = glm::vec4(0);
}

void Player::SetAnimation(const std::string& name, bool loops, float blend) {
	if (entity.currentAnimation != name) {
		entity.ChangeAnimation(name, loops, blend);
	}
}

void Player::UpdateAnimation(float dt) {
	if (attackIndex != 0 || plungeRecover > 0) {
		return; // the attack (or the plunge landing) drives the animation
	}

	const float speed = glm::length(horizontalVelocity);
	// pick the locomotion clip with some hysteresis, so it does not flicker at a threshold
	if (locomotion == "Idle" && speed > 2.0f) {
		locomotion = "Walk";
	}
	if (locomotion == "Walk" && speed > 20.0f) {
		locomotion = "Run";
	}
	if (locomotion == "Walk" && speed < 1.0f) {
		locomotion = "Idle";
	}
	if (locomotion == "Run" && speed < 16.0f) {
		locomotion = "Walk";
	}
	if (locomotion == "Run" && sprintHeld && speed > 46.0f) {
		locomotion = "Sprint";
	}
	if (locomotion == "Sprint" && (!sprintHeld || speed < 42.0f)) {
		locomotion = "Run";
	}
	if (locomotion != "Idle" && speed < 1.0f) {
		locomotion = "Idle";
	}

	SetAnimation(locomotion, true, 0.2f);

	// playback speed matched to the ground speed (measured from the clips' foot motion:
	// at 1x, Walk covers ~2.3 units/s, Run ~21 and Sprint ~22), so the feet do not slide
	float rate = 1.0f;
	if (locomotion == "Idle") {
		rate = 1.2f;
	} else if (locomotion == "Walk") {
		rate = glm::clamp(speed / 2.3f, 1.0f, 5.0f);
	} else if (locomotion == "Run") {
		rate = glm::clamp(speed / 21.0f, 0.8f, 2.4f);
	} else if (locomotion == "Sprint") {
		rate = glm::clamp(speed / 22.0f, 1.5f, 3.0f);
	}
	if (!Grounded()) {
		rate *= 0.35f; // no jump clip: slow the cycle down in the air
	}
	entity.playbackSpeed = rate;
}

glm::vec3 Player::getForwardVector() {
	return glm::normalize(glm::rotate(glm::vec3(0, 0, 1), glm::radians(playerRot.z), glm::vec3(0, 1, 0)));
}

Player* Player::GetInstance() {
	if (!instance) {
		instance = new Player();
	}
	return instance;
}

void Player::DestroyInstance() {
	delete instance;
	instance = nullptr;
}

void Player::SetHP(int newHP) {
	hp = newHP;
}
int Player::GetHP() {
	return hp;
}
void Player::SetMaxHP(int newMaxHP) {
	maxHP = newMaxHP;
}
int Player::GetMaxHP() {
	return maxHP;
}

bool Player::LoseHP(int hpLoss, btVector3 origin) {
	if (dead || invulnerableTimer.IsInCooldown() || dodgeGrace > 0) {
		return false;
	}

	timeSinceHurt = 0;
	invulnerableTimer.Reset();
	hp = std::max(0, hp - hpLoss);
	attackIndex = 0; // getting hit interrupts the swing
	attackActive = attackQueued = false;
	plunging = false;
	if (hp <= 0) {
		dead = true;
		deathTime = 0;
		SetVelocity(btVector3(0, GetVelocity().y(), 0));
		return true;
	}

	knockback.Reset();
	// push away from what hit us, a little upwards
	btVector3 direction = GetWorldPosition() - origin;
	direction.setY(0);
	direction = direction.length2() > 1e-6f ? direction.normalized() : Maths::GlmToBullet(-getForwardVector());
	SetVelocity(direction * 45.0f + btVector3(0, 22, 0));
	return true;
}

void Player::Heal(int amount) {
	hp = std::min(maxHP, hp + amount);
}

void Player::UpdateDeath(float dt) {
	// falls over (the model stands up with a -90 degree turn: back to 0 lies it down)
	deathTime += dt;
	float t = glm::clamp(deathTime / 0.7f, 0.0f, 1.0f);
	playerRot.x = -90.0f + 75.0f * t * t;
	SetAnimation("Idle", true, 0.2f);
	entity.playbackSpeed = std::max(0.0f, 1.0f - t);
	btVector3 v = GetVelocity();
	SetVelocity(btVector3(v.x() * 0.9f, v.y(), v.z() * 0.9f));
}

void Player::Revive(btVector3 spawn) {
	ResetForNewLevel(spawn);
}

void Player::Teleport(btVector3 position) {
	SetPosition(position);
	SetVelocity(btVector3(0, 0, 0));
	horizontalVelocity = lungeVelocity = glm::vec3(0);
	plunging = false;
	dodgeTime = 0;
}

void Player::UpdateDodge(float dt) {
	if (dodgeTime > 0) {
		dodgeTime -= dt;
		float k = glm::clamp(dodgeTime / PlayerTuning::DODGE_TIME, 0.0f, 1.0f);
		glm::vec3 v = dodgeDirection * PlayerTuning::DODGE_SPEED * (0.35f + 0.65f * k);
		SetVelocity(btVector3(v.x, std::min(GetVelocity().y(), 0.0f), v.z));
		horizontalVelocity = v;
		if (dodgeTime <= 0) {
			// keep some of the speed: the dodge flows into running
			horizontalVelocity = dodgeDirection * runSpeed * 0.8f;
			SetVelocity(btVector3(horizontalVelocity.x, GetVelocity().y(), horizontalVelocity.z));
		}
		return;
	}
	if (!dodgePressed || dodgeCooldown > 0 || knockback.IsInCooldown()) {
		return;
	}
	glm::vec3 camForward = glm::normalize(glm::vec3(cameraForward.x, 0, cameraForward.z));
	glm::vec3 dir = camForward * moveInput.y + glm::vec3(-camForward.z, 0, camForward.x) * moveInput.x;
	dodgeDirection = glm::length(dir) > 0.1f ? glm::normalize(dir) : getForwardVector();
	playerRot.z = glm::degrees(std::atan2(dodgeDirection.x, dodgeDirection.z));
	dodgeTime = PlayerTuning::DODGE_TIME;
	dodgeCooldown = PlayerTuning::DODGE_COOLDOWN;
	dodgeGrace = PlayerTuning::DODGE_INVULNERABLE; // a little longer than the dash itself
	attackIndex = 0;
	attackActive = attackQueued = false;
	SetAnimation("Sprint", true, 0.05f);
	entity.playbackSpeed = 3.2f;
	swordSounds[rand() % 6]->Play();
}

void Player::StartPlunge() {
	plunging = true;
	attackIndex = 0;
	attackActive = false;
	entity.ChangeAnimation("AtackDouble", false, 0.05f);
	entity.time = entity.AnimationDuration() * 0.45f; // the downward swing
	entity.playbackSpeed = 0.15f;
	horizontalVelocity = glm::vec3(0);
	SetVelocity(btVector3(0, -PlayerTuning::PLUNGE_SPEED, 0));
	attackScreams[rand() % 10]->Play();
}

void Player::UpdatePlunge(float dt) {
	SetVelocity(btVector3(0, -PlayerTuning::PLUNGE_SPEED, 0));
	if (!Grounded() && heightAboveGround > 0.9f) {
		return;
	}
	plunging = false;
	plungeRecover = 0.3f;
	glm::vec3 me = Maths::BulletToGlm(GetWorldPosition());
	plungeImpact = true;
	plungeImpactAt = me - glm::vec3(0, 6, 0);
	swordSounds[rand() % 6]->Play();
	if (State* state = Game::GetInstance()->GetState()) {
		for (GameObject* go : state->GetGameObjects()) {
			auto* obj = go->As<PhysicsObject>();
			if (obj == nullptr || obj->Remove()) {
				continue;
			}
			glm::vec3 to = Maths::BulletToGlm(obj->GetWorldPosition()) - me;
			to.y = 0;
			if (glm::length(to) > PlayerTuning::PLUNGE_RADIUS) {
				continue;
			}
			if (auto* enemy = obj->As<Enemy>(); enemy && !enemy->IsDying()) {
				enemy->ReceiveDamage(PlayerTuning::PLUNGE_DAMAGE);
				hitConfirm = true;
			} else if (auto* boss = obj->As<Boss>()) {
				if (boss->OnSwordHit()) {
					hitConfirm = true;
				}
			}
		}
	}
	if (hitConfirm) {
		Game::GetInstance()->HitStop(0.08f);
	}
	SetAnimation("Standing", false, 0.1f);
	entity.playbackSpeed = 2.0f;
}
