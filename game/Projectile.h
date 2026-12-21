/*
 * Projectile.h
 *
 * The occupiers' energy orbs (spitters, the King). They hurt only the player; a sword
 * strike sends them back at whoever shot them, and then they hurt the occupiers.
 */

#ifndef GAME_PROJECTILE_H_
#define GAME_PROJECTILE_H_

#include "../engine/PhysicsObject.h"

class Projectile : public PhysicsObject {
public:
	// shooter: where a strike sends it back (may be gone by then)
	Projectile(btVector3 position, btVector3 velocity, int damage, PhysicsObject* shooter);

	void Update(float dt) override;
	void OnCollision(PhysicsObject* other) override;
	void Reflect();
	bool IsReflected() const { return reflected; }

private:
	btVector3 velocity;
	int damage;
	PhysicsObject* shooter;
	bool reflected = false;
	float age = 0;
	float spin = 0;
};

#endif /* GAME_PROJECTILE_H_ */
