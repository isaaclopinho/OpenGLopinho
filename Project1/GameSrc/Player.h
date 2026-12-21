#pragma once

#include "../PhysicsObject.h"
#include "../MasterRenderer.h"
#include "../InputManager.h"
#include "../Game.h"
#include "../Timer.h"
#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>

class Player : public PhysicsObject {
	
public:
	Entity entity;
	Player();
	~Player();
	void Update(float dt) override;
    void land();
	void Render() override;
    glm::vec3 getPlayerPos() { return playerPos; };
    glm::vec3 getPlayerRot() { return playerRot; };
    void SetHP(int newHP);
    int GetHP();
    void SetMaxHP(int newMaxHP);
    int GetMaxHP();
    void LoseHP(int hpLoss, btVector3 origin);
	glm::vec3 getForwardVector();
//    btRigidBody* getRB() override {return playerRigidBody;};
	static Player* getInstance();
    void Dash();

	glm::vec2 limitX = glm::vec2();
	glm::vec2 limitZ = glm::vec2();

	bool atacou = false;
	float timeAtack = 0;
	float random = 0;

private:

	static Player* instance;
	float turnAngle, maxSpeed, maxMoveForce;
	void CheckCoolDowns();
	void CheckInput(float dt);
	void PlayerJump();
	void PlayerMove(float horizontalInput, float verticalInput, int newRot, float dt);

	bool canJump;
//    float jumpCoolDown, jumpTimeStamp;
    Timer jump, invulneravel, ataque, knockback, dash;
    glm::vec3 playerPos = glm::vec3(0, 10, 0); //starting position
    glm::vec3 playerRot = glm::vec3(-90, 0, 0); //starting rotation?
	int walkSpeed;
    int maxHP;
    int hp;

	float velocity, velocityStep, maxVelocity, minVelocity;

	void ControlSpeed();
	void AnimationController(float dt);

	float dt;
	std::unique_ptr<AudioSource> attackScreams[10];
	std::unique_ptr<AudioSource> swordSounds[6];
	bool playSwordSound;
	float elapsedTime;
};
