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
