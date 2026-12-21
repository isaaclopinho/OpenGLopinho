/*
 * Projectile.cpp
 */

#include "Projectile.h"

#include "Boss.h"
#include "Hitbox.h"
#include "Player.h"

Projectile::Projectile(Entity* entity)
	: PhysicsObject(10, PhysicsShape::BOX, btVector3(0, 0, 0), entity) {
}

void Projectile::OnCollision(PhysicsObject* other) {
	if (dynamic_cast<Hitbox*>(other)) {
		return; // attack boxes don't stop it (the sword reflects it, see Hitbox)
	}
	if (!reflected) {
		RequestRemove();
		return;
	}
	if (other->Is<Player>()) {
		return;
	}
	if (auto* boss = dynamic_cast<Boss*>(other)) {
		boss->ReceiveDamage(REFLECTED_DAMAGE);
	}
	RequestRemove(); // (reflected shots used to fly on forever when they missed)
}

void Projectile::Reflect() {
	reflected = true;
	SetVelocity(GetVelocity() * -1);
}

bool Projectile::IsReflected() const {
	return reflected;
}
