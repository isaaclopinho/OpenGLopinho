#pragma once

#include "../PhysicsObject.h"
#include "../Timer.h"

class Enemy: public PhysicsObject{
    
    enum EnemyStates {
        IDLE,
        WALKING,
        ATTACKING
    };
    
    EnemyStates currentState;
    
public:
    Enemy(float mass, PhysicsShape shape, btVector3 inercia, Entity* e);
    ~Enemy();
    void RecieveDamage(int damage);
    bool PlayerNearby();
    Timer invulneravel;
    Timer walkCD;
    Timer attCD;
    Timer atkAnimation;
    void Update(float dt) override;
    int damage = 10;

	glm::vec2 limitX = glm::vec2();
	glm::vec2 limitZ = glm::vec2();

private:
    int health;
};
