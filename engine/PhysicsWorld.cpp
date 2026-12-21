/*
 * PhysicsWorld.cpp
 *
 * Author: Thiago Dantas
 */

#include "PhysicsWorld.h"

#include <cstdio>

struct YourOwnFilterCallback : public btOverlapFilterCallback {
	// return true when pairs need collision
	bool needBroadphaseCollision(btBroadphaseProxy* proxy0, btBroadphaseProxy* proxy1) const override {
		bool collides = (proxy0->m_collisionFilterGroup & proxy1->m_collisionFilterMask) != 0;
		collides = collides && (proxy1->m_collisionFilterGroup & proxy0->m_collisionFilterMask);

		// add some additional logic here that modified 'collides'
		return collides;
	}
};

PhysicsWorld::PhysicsWorld() {
	broadphase = new btDbvtBroadphase();
	collisionConfiguration = new btDefaultCollisionConfiguration();
	dispatcher = new btCollisionDispatcher(collisionConfiguration);
	solver = new btSequentialImpulseConstraintSolver();
	world = new btDiscreteDynamicsWorld(dispatcher, broadphase, solver, collisionConfiguration);
	world->setGravity(btVector3(0, -98, 0));
	testDidCollided = false;
	debugDrawer = new BulletDebugDrawer();
	debugDrawer->setDebugMode(btIDebugDraw::DBG_DrawWireframe);
	world->setDebugDrawer(debugDrawer);
	btOverlapFilterCallback* filterCallback = new YourOwnFilterCallback();
	world->getPairCache()->setOverlapFilterCallback(filterCallback);
}

PhysicsWorld::~PhysicsWorld() {
	delete world;
	delete solver;
	delete collisionConfiguration;
	delete dispatcher;
	delete broadphase;
	delete debugDrawer;
}

void PhysicsWorld::UpdateWorld(float dt) {
	// fixed 1/60 s steps, as many as the frame needs: with Bullet's default of one step
	// per call, the world ran slower than real time whenever a frame took over 16 ms
	world->stepSimulation(dt, 8, 1.0f / 60.0f);

	// tell both objects of every touching pair; the game rules live in the objects
	// (Player, Hitbox, projectiles...), not here
	const int num = world->getDispatcher()->getNumManifolds();
	for (int i = 0; i < num; i++) {
		btPersistentManifold* contact = world->getDispatcher()->getManifoldByIndexInternal(i);
		if (contact->getNumContacts() <= 0) {
			continue;
		}
		testDidCollided = true;
		// every body added to the world belongs to a PhysicsObject (see the user pointer)
		PhysicsObject* a = (PhysicsObject*)contact->getBody0()->getUserPointer();
		PhysicsObject* b = (PhysicsObject*)contact->getBody1()->getUserPointer();
		if (!a || !b) {
			continue;
		}
		a->OnCollision(b);
		b->OnCollision(a);
	}
}

void PhysicsWorld::DebugDraw() {
	world->debugDrawWorld();
}

// Two bodies collide when each one's layer is in the other's mask
void PhysicsWorld::AddPhysicsObject(PhysicsObject* obj, int layer, int mask) {
	obj->SetLayer(layer);
	world->addRigidBody(obj->GetPhysicsBody(), layer, mask);
}

// Adds the body with Bullet's default filtering (collides with everything)
void PhysicsWorld::AddPhysicsObject(PhysicsObject* obj) {
	world->addRigidBody(obj->GetPhysicsBody());
}

void PhysicsWorld::RemovePhysicsObject(PhysicsObject* obj) {
	world->removeRigidBody(obj->GetPhysicsBody());
}

void PhysicsWorld::AddRigidBody(btRigidBody* body) {
	world->addRigidBody(body);
}

void PhysicsWorld::RemoveRigidBody(btRigidBody* body) {
	world->removeRigidBody(body);
}

namespace {
struct FilteredRay : public btCollisionWorld::ClosestRayResultCallback {
	const btCollisionObject* ignore;
	FilteredRay(const btVector3& from, const btVector3& to, const btCollisionObject* ignore)
		: ClosestRayResultCallback(from, to), ignore(ignore) {}
	bool needsCollision(btBroadphaseProxy* proxy) const override {
		if (proxy->m_clientObject == ignore) {
			return false;
		}
		return (proxy->m_collisionFilterGroup & m_collisionFilterMask) != 0;
	}
};
} // namespace

bool PhysicsWorld::Raycast(const btVector3& from, const btVector3& to, int mask, RayHit& hit, const PhysicsObject* ignore) const {
	FilteredRay ray(from, to, ignore ? const_cast<PhysicsObject*>(ignore)->GetPhysicsBody() : nullptr);
	ray.m_collisionFilterMask = mask;
	world->rayTest(from, to, ray);
	if (!ray.hasHit()) {
		return false;
	}
	hit.object = static_cast<PhysicsObject*>(ray.m_collisionObject->getUserPointer());
	hit.point = ray.m_hitPointWorld;
	hit.normal = ray.m_hitNormalWorld;
	hit.fraction = ray.m_closestHitFraction;
	return true;
}
