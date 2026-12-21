/*
 * PhysicsObject.cpp
 */

#include "PhysicsObject.h"

#include <glm/gtx/rotate_vector.hpp>

// Body placed where the entity is (position, rotation and scale come from it)
PhysicsObject::PhysicsObject(float mass, PhysicsShape shape, btVector3 inertia, Entity* e)
	: mass(mass), inertia(inertia), bodyPosition(Maths::GlmToBullet(e->position)) {
	entity = e;
	btVector3 rotation = Maths::GlmToBullet(e->rotation);
	bodyRotation = btQuaternion();
	bodyRotation.setEulerZYX(rotation.getX(), rotation.getY(), rotation.getZ());
	btVector3 scale = Maths::GlmToBullet(e->scale);
	bodyScale = scale;
	switch (shape) {
	case PhysicsShape::BOX:
		// height, width, depth
		collisionShape = new btBoxShape(scale);
		break;
	case PhysicsShape::CAPSULE:
		// radius, height
		collisionShape = new btCapsuleShape(scale.x(), scale.y());
		break;
	case PhysicsShape::CYLINDER:
		// radius bottom, height, radius top
		collisionShape = new btCylinderShape(scale);
		break;
	case PhysicsShape::SPHERE:
		// radius
		collisionShape = new btSphereShape(scale.x());
		break;
	}
	remove = false;
	motionState = new btDefaultMotionState(btTransform(this->bodyRotation, this->bodyPosition));
	this->collisionShape->calculateLocalInertia(this->mass, this->inertia);
	btRigidBody::btRigidBodyConstructionInfo bodyCI = btRigidBody::btRigidBodyConstructionInfo(this->mass, this->motionState, this->collisionShape, this->inertia);
	bodyCI.m_friction = 0.8;
	body = new btRigidBody(bodyCI);

	body->setUserPointer(this); // collision events find the PhysicsObject through it
}

// Body with its own transform; the entity, if any, follows the body
PhysicsObject::PhysicsObject(float mass, PhysicsShape shape, btVector3 position, btVector3 rotation,
	btVector3 scale, btVector3 inertia, Entity* e)
	: mass(mass), bodyPosition(position) {
	entity = e;
	bodyRotation = btQuaternion();
	bodyRotation.setEulerZYX(rotation.getX(), rotation.getY(), rotation.getZ());
	bodyScale = scale;
	switch (shape) {
	case PhysicsShape::BOX:
		// height, width, depth
		collisionShape = new btBoxShape(scale);
		break;
	case PhysicsShape::CAPSULE:
		collisionShape = new btCapsuleShape(scale.x(), scale.y());
		break;
	case PhysicsShape::CYLINDER:
		// radius, height
		collisionShape = new btCylinderShape(scale);
		break;
	case PhysicsShape::SPHERE:
		collisionShape = new btSphereShape(scale.x());
		break;
	}

	motionState = new btDefaultMotionState(btTransform(this->bodyRotation, this->bodyPosition));
	this->collisionShape->calculateLocalInertia(this->mass, this->inertia);
	btRigidBody::btRigidBodyConstructionInfo bodyCI = btRigidBody::btRigidBodyConstructionInfo(this->mass, this->motionState, this->collisionShape, this->inertia);
	bodyCI.m_friction = 0.8;
	body = new btRigidBody(bodyCI);

	body->setUserPointer(this); // collision events find the PhysicsObject through it
}

PhysicsObject::~PhysicsObject() {
	// the state takes the body out of its physics world before deleting the object
	delete body;
	delete motionState;
	delete collisionShape;
	if (ownsEntity) {
		delete entity;
	}
}

void PhysicsObject::ApplyForce(btVector3 direction) {
	body->applyCentralImpulse(direction);
}
void PhysicsObject::SetPosition(btVector3 position) {
	bodyPosition = body->getWorldTransform().getOrigin();

	body->translate(position - bodyPosition);

	body->activate();
}
void PhysicsObject::Translate(btVector3 position) {
	body->translate(position);
	body->activate();
}
void PhysicsObject::SetVelocity(btVector3 velocity) {
	body->setLinearVelocity(velocity);
}
btVector3 PhysicsObject::GetVelocity() {
	return body->getLinearVelocity();
}
btTransform PhysicsObject::GetWorldTransForm() {
	return body->getWorldTransform();
}

void PhysicsObject::ToggleGravity(bool flag) {
	if (flag == true) {
		body->setGravity(btVector3(0, -98, 0));
	} else {
		body->setGravity(btVector3(0, 0, 0));
	}
}

btVector3 PhysicsObject::GetWorldPosition() {
	return body->getWorldTransform().getOrigin();
}

btVector3 PhysicsObject::GetInterpolatedPosition() {
	btTransform t;
	motionState->getWorldTransform(t);
	return t.getOrigin();
}

void PhysicsObject::OnCollision(PhysicsObject* /*other*/) {
}

btVector3 PhysicsObject::GetScale() {
	return bodyScale;
}

btVector3 PhysicsObject::GetWorldRotation() {
	btScalar rot[3];
	btMatrix3x3 rotMatrix = btMatrix3x3(body->getWorldTransform().getRotation());
	rotMatrix.getEulerZYX(rot[0], rot[1], rot[2]);
	return btVector3(rot[0], rot[1], rot[2]);
}

void PhysicsObject::Update(float dt) {
	if (entity != nullptr) {
		entity->Update(dt);
		entity->position = Maths::BulletToGlm(GetInterpolatedPosition());
		entity->position.y -= GetScale().getY() / 2;
	}
}

void PhysicsObject::Render() {
	if (entity != nullptr) {
		MasterRenderer::GetInstance().ProcessEntity(entity);
	}
};

glm::vec3 PhysicsObject::GetForwardVector() {
	glm::vec3 forward = glm::rotate(glm::vec3(0, 0, 1), glm::radians(GetRot().z), glm::vec3(0, 1, 0));
	forward = normalize(forward);
	return forward;
}

// false: the body passes through others (still reporting collisions, like a trigger)
void PhysicsObject::ToggleContact(bool flag) {
	int flags = body->getCollisionFlags();
	int contact = btCollisionObject::CollisionFlags::CF_NO_CONTACT_RESPONSE;
	flags = (flag == false ? flags | contact : flags & ~contact);
	body->setCollisionFlags(flags);
}

void PhysicsObject::SetRotation(btVector3 rotation) {
	bodyRotation = btQuaternion();
	bodyRotation.setEulerZYX(rotation.getX(), rotation.getY(), rotation.getZ());
}
