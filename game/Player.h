/*
 * Player.h
 *
 * The samurai: movement relative to the camera, jump, dash and attack combos.
 */

#ifndef GAME_PLAYER_H_
#define GAME_PLAYER_H_

#include <set>

#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>

#include "../engine/Game.h"
#include "../engine/InputManager.h"
#include "../engine/MasterRenderer.h"
#include "../engine/PhysicsObject.h"
#include "../engine/Timer.h"

// Third-person action character: camera-relative movement with acceleration, smooth turning,
// a jump with coyote time / input buffering, animation cross-fades matched to the speed,
// and a two-hit sword combo with active hit windows, target assist and hit-stop.
class Player : public PhysicsObject {
public:
	Entity entity;
	Player();
	~Player();
	void Update(float dt) override;
	void Land(); // called by the physics world while the player touches the floor
	void Render() override;
	glm::vec3 GetPlayerPos() { return playerPos; };
	glm::vec3 GetPlayerRot() { return playerRot; };
	void SetHP(int newHP);
	int GetHP();
	void SetMaxHP(int newMaxHP);
	int GetMaxHP();
	void LoseHP(int hpLoss, btVector3 origin);
	glm::vec3 getForwardVector();
	static Player* GetInstance();
	// Frees the player (its sounds and model) before the audio and OpenGL contexts go away
	static void DestroyInstance();
	void Dash();

	// Movement is relative to the camera: the level sets this every frame
	void SetCameraForward(glm::vec3 groundForward) { cameraForward = groundForward; }
	// 0 (still) .. 1 (running): lets the camera swing behind the player while moving
	float MoveAmount() const;
	// How much the camera should swing behind the player: only while moving away from the
	// camera (swinging while strafing would turn 'right' with it and run the player in circles)
	float CameraFollowAmount() const { return MoveAmount() * std::max(0.0f, moveInput.y); }
	// The level shakes the camera when this returns true (an attack connected)
	bool ConsumeHitConfirm() {
		bool h = hitConfirm;
		hitConfirm = false;
		return h;
	}

	// Attack: the player's hitbox reports what it overlaps; damage lands only in a hit window
	void OnAttackOverlap(PhysicsObject* target);
	// What touching things does to the player (floor, enemies, projectiles)
	void OnCollision(PhysicsObject* other) override;
	// Fresh start for a new game: full health, at spawn, nothing in progress
	void ResetForNewLevel(btVector3 spawn);
	bool IsAttacking() const { return attackIndex != 0; }
	bool IsAttackActive() const { return attackActive; }

	glm::vec2 limitX = glm::vec2();
	glm::vec2 limitZ = glm::vec2();

private:
	static Player* instance;

	void ReadInput(float dt);
	void UpdateMovement(float dt);
	void UpdateAttack(float dt);
	void StartAttack(int index);
	void FaceNearestTarget();
	void UpdateAnimation(float dt);
	void SetAnimation(const std::string& name, bool loops, float blend);
	bool Grounded() const { return timeSinceGrounded < coyoteTime; }

	Timer invulnerableTimer, knockback, dash;
	glm::vec3 playerPos = glm::vec3(0, 10, 0);
	glm::vec3 playerRot = glm::vec3(-90, 0, 0); // x: model correction, z: facing (degrees)
	int maxHP;
	int hp;

	// --- tuning (world units: the player is ~16 tall, gravity is 98 units/s^2)
	const float walkSpeed = 10.0f; // analog stick pushed a little
	const float runSpeed = 40.0f; // default
	const float sprintSpeed = 56.0f; // holding Shift / LB
	const float groundAcceleration = 220.0f;
	const float groundDeceleration = 280.0f;
	const float airAcceleration = 70.0f;
	const float turnSharpness = 16.0f; // higher turns faster towards the move direction
	const float jumpHeight = 11.0f;
	const float fallGravityMultiplier = 1.8f; // falls faster than it rises: snappier jumps
	const float lowJumpGravityMultiplier = 1.6f; // releasing jump early gives a lower jump...
	const float minJumpHoldTime = 0.1f; // ...but a quick tap still gives a decent hop
	const float coyoteTime = 0.12f; // can still jump shortly after leaving the ground
	const float jumpBufferTime = 0.15f; // a jump pressed just before landing still happens

	// --- input (this frame)
	glm::vec2 moveInput = glm::vec2(0); // x: right, y: forward, length <= 1
	bool sprintHeld = false, jumpHeld = false;
	float jumpBuffer = 0;
	bool attackPressed = false;

	// --- movement state
	glm::vec3 cameraForward = glm::vec3(0, 0, 1);
	glm::vec3 horizontalVelocity = glm::vec3(0);
	float timeSinceGrounded = 1;
	bool jumping = false;
	float jumpTime = 0; // since the jump started

	// --- attack state
	int attackIndex = 0; // 0: none, 1: first hit, 2: second hit (combo)
	bool attackQueued = false;
	bool attackActive = false; // inside a hit window
	int attackWindow = -1; // hit window we are in (targets can be hit once per window)
	std::set<PhysicsObject*> hitTargets;
	glm::vec3 lungeVelocity = glm::vec3(0);
	bool hitConfirm = false;

	// --- animation state
	std::string locomotion = "Idle";

	std::unique_ptr<AudioSource> attackScreams[10];
	std::unique_ptr<AudioSource> swordSounds[6];
};

#endif /* GAME_PLAYER_H_ */
