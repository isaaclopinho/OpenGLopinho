/*
 * Hitbox.cpp
 *
 * Author: Thiago Dantas
 */

#include "Hitbox.h"

#include <cstdio>

#include "Boss.h"
#include "Enemy.h"
#include "Player.h"
#include "Projectile.h"

Hitbox::Hitbox(btVector3 position, btVector3 rotation, btVector3 scale, Entity* e)
	: PhysicsObject(0, BOX, position, rotation, scale, btVector3(0, 0, 0), e) {
	entity = e;
	ToggleContact(false); // overlaps without pushing
}

void Hitbox::Update(float dt) {
	if (owner != nullptr) {
		if (!owner->Remove()) {
			btVector3 ownerPos = owner->GetWorldPosition();
			ownerPos.setY(ownerPos.getY() + 5);
			SetPosition(Maths::GlmToBullet(owner->GetForwardVector()) * dist + ownerPos);
			PhysicsObject::Update(dt);
		} else {
			remove = true;
		}
	}
}

// The player's sword box: reflects projectiles and damages what it touches, but only in a
// hit window of the attack (enemy boxes, "EnemyTrigger", are handled by the Player)
void Hitbox::OnCollision(PhysicsObject* other) {
	if (owner != Player::GetInstance()) { // enemy boxes are handled by the Player
		return;
	}
	Player* player = Player::GetInstance();
	if (auto* projectile = dynamic_cast<Projectile*>(other)) {
		if (player->IsAttackActive() && !projectile->IsReflected()) {
			projectile->Reflect();
		}
	} else if (other->Is<Enemy>() || other->Is<Boss>()) {
		player->OnAttackOverlap(other);
	}
}
