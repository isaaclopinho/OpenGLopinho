//
//  Hitbox.cpp
//  OpenGLopinho2
//
//  Created by Thiago Dantas on 08/07/18.
//  Copyright © 2018 Thiago Dantas. All rights reserved.
//

#include <cstdio>
#include "Hitbox.h"
#include "Player.h"


//PhysicsObject(mass, shape, position, rotation, btVector3 scale, btVector3 inercia, Entity* e = NULL);
Hitbox::Hitbox(btVector3 position, btVector3 rotation, btVector3 scale, Entity* e): PhysicsObject(0,Box, position, rotation, scale, btVector3(0,0,0), e){
    entity = e;
    toggleContact(false);// desativa contato
    type = "Trigger"; // tag = trigger;
    dist = 12.0f; //distancia a frente que a hitbox deve ficar;
}

void Hitbox::Update(float dt){
    if (owner != nullptr ){
        if (!owner->Remove()){
            btVector3 ownerPos = owner->getWorldPosition();
            ownerPos.setY(ownerPos.getY()+5);
            setPosition(Maths::glmToBullet(owner->getForwardVector()) * dist + ownerPos);
            PhysicsObject::Update(dt);
        } else {
            remove = true;
        }
    }
}

// The player's sword box: reflects projectiles and damages what it touches, but only in a
// hit window of the attack (enemy boxes, "EnemyTrigger", are handled by the Player)
void Hitbox::OnCollision(PhysicsObject* other){
    if (!Is("Trigger") || owner != Player::getInstance())
        return;
    Player* player = Player::getInstance();
    if (other->Is("Projectile") && player->IsAttackActive()) {
        other->setVelocity(other->getVelocity() * (-1));
        other->type = "Reflect";
    } else if (other->Is("Enemy") || other->Is("Boss")) {
        player->OnAttackOverlap(other);
    }
}
