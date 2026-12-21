/*
 * Projectile.h
 *
 * The boss' projectile; the player's attack reflects it back at the boss.
 */

#ifndef GAME_PROJECTILE_H_
#define GAME_PROJECTILE_H_

#include "../engine/PhysicsObject.h"

class Projectile : public PhysicsObject {
public:
	static constexpr int REFLECTED_DAMAGE = 250;

	explicit Projectile(Entity* entity);

	void OnCollision(PhysicsObject* other) override;
	void Reflect();
	bool IsReflected() const;

private:
	bool reflected = false;
};

#endif /* GAME_PROJECTILE_H_ */
