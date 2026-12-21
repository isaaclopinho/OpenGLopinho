/*
 * PhysicsWorld.h
 *
 * The Bullet dynamics world: fixed-step simulation, collision layers and
 * collision events.
 *
 * Author: Thiago Dantas
 */

#ifndef PHYSICSWORLD_H_
#define PHYSICSWORLD_H_

#include <btBulletDynamicsCommon.h>

#include "BulletDebugDrawer.h"
#include "PhysicsObject.h"

struct RayHit {
	PhysicsObject* object = nullptr;
	btVector3 point;
	btVector3 normal;
	float fraction = 1; // 0 at the start of the ray, 1 at its end
};

class PhysicsWorld {
public:
	PhysicsWorld();
	~PhysicsWorld();

	void DebugDraw();
	void UpdateWorld(float dt);
	void AddPhysicsObject(PhysicsObject* obj);
	// layer: the object's collision layer; mask: the layers it collides with (both ways)
	void AddPhysicsObject(PhysicsObject* obj, int layer, int mask = -1);
	void RemovePhysicsObject(PhysicsObject* obj);
	void AddRigidBody(btRigidBody* body);
	void RemoveRigidBody(btRigidBody* body);
	// Closest body on the segment whose layer is in mask (ignore: skipped, e.g. the caster)
	bool Raycast(const btVector3& from, const btVector3& to, int mask, RayHit& hit, const PhysicsObject* ignore = nullptr) const;

private:
	BulletDebugDrawer* debugDrawer;
	btBroadphaseInterface* broadphase;
	btDefaultCollisionConfiguration* collisionConfiguration;
	btCollisionDispatcher* dispatcher;
	btSequentialImpulseConstraintSolver* solver;
	btDiscreteDynamicsWorld* world;
	bool testDidCollided;
};

#endif /* PHYSICSWORLD_H_ */
