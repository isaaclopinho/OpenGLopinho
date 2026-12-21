/*
 * PhysicsObject.h
 *
 * A Bullet rigid body tied to an Entity; receives OnCollision events.
 */

#ifndef PHYSICSOBJECT_H_
#define PHYSICSOBJECT_H_

#include <iostream>

#include "Entity.h"
#include "GameObject.h"
#include "MasterRenderer.h"

enum PhysicsShape {
	BOX,
	CAPSULE,
	SPHERE,
	CYLINDER
};

class PhysicsObject : public GameObject {
public:
	Entity* entity;
	// false when the entity belongs to someone else (the Player passes its own member)
	bool ownsEntity = true;
	PhysicsObject(float mass, PhysicsShape shape, btVector3 inertia, Entity* e);
	PhysicsObject(float mass, PhysicsShape shape, btVector3 position, btVector3 rotation,
		btVector3 scale, btVector3 inertia, Entity* e = nullptr);

	~PhysicsObject() override;
	void Update(float dt) override;
	void Render() override;

	btVector3 GetWorldPosition();
	// Position to draw at: physics runs in fixed 1/60 s steps, and the motion state holds
	// the transform interpolated to the present moment (smooth at any frame rate)
	btVector3 GetInterpolatedPosition();
	// Called by the physics world for every object this one touches (once per frame)
	virtual void OnCollision(PhysicsObject* other);
	btVector3 GetWorldRotation();
	btTransform GetWorldTransForm();
	btRigidBody* GetPhysicsBody() { return body; };
	void ApplyForce(btVector3 direction);
	void SetPosition(btVector3 position);
	void Translate(btVector3 position);
	void SetVelocity(btVector3 velocity);
	btVector3 GetVelocity();
	void ToggleGravity(bool flag);
	void ToggleContact(bool flag);
	void SetRotation(btVector3 rotation);
	btVector3 GetScale();
	glm::vec3 GetForwardVector();
	glm::vec3 GetRot() { return entity->rotation; };
	glm::vec3 GetPos() { return entity->position; };
	// Collision layer given to PhysicsWorld::AddPhysicsObject (0 when added without one)
	int GetLayer() const { return layer; }
	void SetLayer(int newLayer) { layer = newLayer; }

private:
	btRigidBody* body;
	btCollisionShape* collisionShape;
	btVector3 bodyPosition;
	btQuaternion bodyRotation;
	btDefaultMotionState* motionState;

	btVector3 bodyScale;
	btScalar mass;
	btVector3 inertia;
	int layer = 0;
	void CheckInput();
	void PlayerMove();
};

#endif /* PHYSICSOBJECT_H_ */
