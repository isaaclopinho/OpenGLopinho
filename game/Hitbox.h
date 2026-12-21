/*
 * Hitbox.h
 *
 * Attack area that follows its owner while an attack is active.
 *
 * Author: Thiago Dantas
 */

#ifndef GAME_HITBOX_H_
#define GAME_HITBOX_H_

#include "../engine/PhysicsObject.h"

class Hitbox : public PhysicsObject {
public:
	PhysicsObject* owner = nullptr;
	Hitbox(btVector3 position, btVector3 rotation, btVector3 scale, Entity* e = nullptr);
	~Hitbox() = default;
	void Update(float dt) override;
	void OnCollision(PhysicsObject* other) override;
	float dist = 12.0f; // how far in front of the owner

private:
};

#endif /* GAME_HITBOX_H_ */
