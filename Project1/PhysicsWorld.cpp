//
//  PhysicsWorld.cpp
//  OpenGLopinho2
//
//  Created by Thiago Dantas on 04/07/18.
//  Copyright © 2018 Thiago Dantas. All rights reserved.
//

#include "PhysicsWorld.h"
#include <cstdio>

struct YourOwnFilterCallback : public btOverlapFilterCallback
{
    // return true when pairs need collision
    bool    needBroadphaseCollision(btBroadphaseProxy* proxy0,btBroadphaseProxy* proxy1) const override
    {
        bool collides = (proxy0->m_collisionFilterGroup & proxy1->m_collisionFilterMask) != 0;
        collides = collides && (proxy1->m_collisionFilterGroup & proxy0->m_collisionFilterMask);
        
        //add some additional logic here that modified 'collides'
        return collides;
    }
};

PhysicsWorld::PhysicsWorld(){
    _broadphase = new btDbvtBroadphase();
    _collisionConfiguration = new btDefaultCollisionConfiguration();
    _dispatcher = new btCollisionDispatcher(_collisionConfiguration);
    _solver = new btSequentialImpulseConstraintSolver();
    _world = new btDiscreteDynamicsWorld(_dispatcher, _broadphase, _solver, _collisionConfiguration);
    _world->setGravity(btVector3(0, -98, 0));
    _testDidCollided = false;
    _debugDrawer = new BulletDebugDrawer();
    _debugDrawer->setDebugMode(btIDebugDraw::DBG_DrawWireframe);
    _world->setDebugDrawer(_debugDrawer);
    btOverlapFilterCallback * filterCallback = new YourOwnFilterCallback();
    _world->getPairCache()->setOverlapFilterCallback(filterCallback);
    
}

PhysicsWorld::~PhysicsWorld(){
    delete _world;
    delete _solver;
    delete _collisionConfiguration;
    delete _dispatcher;
    delete _broadphase;
    delete _debugDrawer;
}


void PhysicsWorld::updateWorld(float dt){
    // fixed 1/60 s steps, as many as the frame needs: with Bullet's default of one step
    // per call, the world ran slower than real time whenever a frame took over 16 ms
    _world->stepSimulation(dt, 8, 1.0f / 60.0f);

    // tell both objects of every touching pair; the game rules live in the objects
    // (Player, Hitbox, projectiles...), not here
    const int num = _world->getDispatcher()->getNumManifolds();
    for (int i = 0; i < num; i++)
    {
        btPersistentManifold* contact = _world->getDispatcher()->getManifoldByIndexInternal(i);
        if (contact->getNumContacts() <= 0)
            continue;
        _testDidCollided = true;
        // every body added to the world belongs to a PhysicsObject (see the user pointer)
        PhysicsObject* a = (PhysicsObject*)contact->getBody0()->getUserPointer();
        PhysicsObject* b = (PhysicsObject*)contact->getBody1()->getUserPointer();
        if (!a || !b)
            continue;
        a->OnCollision(b);
        b->OnCollision(a);
    }
}

void PhysicsWorld::debugDraw(){
    _world->debugDrawWorld();
}

//! Adiciona Objeto com BitMask << USA ESSE MÉTODO!!!
/*!
 \param obj objeto a adicionar o corpo fisico;
 \param objBit bit que representa o objeto.
 \param collides bits que o objeto colide (tem de ser mútuo para ter colisão).
 */
void PhysicsWorld::addPhysicsObject(PhysicsObject *obj, PhysicsBitMask objBit, int collides){
    _world->addRigidBody(obj->getPhysicsBody(), objBit, collides);
}

//! Adiciona Objeto (BIT MASK = 0);
/*!
 \param obj objeto a adicionar o corpo fisico;
 */
void PhysicsWorld::addPhysicsObject(PhysicsObject *obj){
    _world->addRigidBody(obj->getPhysicsBody());
}

void PhysicsWorld::removePhysicsObject(PhysicsObject *obj){
    _world->removeRigidBody(obj->getPhysicsBody());
}

void PhysicsWorld::addRigidBody(btRigidBody* body){
    _world->addRigidBody(body);
}

void PhysicsWorld::removeRigidBody(btRigidBody* body){
    _world->removeRigidBody(body);
}

