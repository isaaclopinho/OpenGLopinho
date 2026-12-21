//
//  Boss.h
//  OpenGLopinho2
//
//  Created by Gabriel Mota Araújo on 08/07/18.
//  Copyright © 2018 Gabriel Mota Araújo. All rights reserved.
//

#pragma once

#include "../PhysicsObject.h"
#include "../Timer.h"

class Boss: public PhysicsObject{
    
    enum BossStates {
        IDLE,
        ATTACKING
    };
    
    BossStates currentState;
    
public:
    Boss(float mass, PhysicsShape shape, btVector3 inercia, Entity* e);
    ~Boss();
    void RecieveDamage(int damage);
    void Update(float dt) override;
    bool atira = false;
    int GetHP();
    int GetMaxHP();

	glm::vec2 limitX = glm::vec2();
	glm::vec2 limitZ = glm::vec2();
    
	bool morto=false;
private:
    int hp, maxHP;
    Timer cd;
};
