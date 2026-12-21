/*
 * Props.cpp
 */

#include "Props.h"

#include <cmath>

#include "../engine/Loader.h"
#include "../engine/MasterRenderer.h"
#include "Player.h"
#include "Tuning.h"

namespace {
std::string ModelPath(const std::string& model) {
	return "models/" + model + "/" + model + ".dae";
}
} // namespace

// ---------------------------------------------------------------- Prop

Prop::Prop(const std::string& model, glm::vec3 centre, glm::vec3 halfExtents, float yawDegrees)
	: PhysicsObject(0, PhysicsShape::BOX, Maths::GlmToBullet(centre), btVector3(0, 0, 0), Maths::GlmToBullet(halfExtents), btVector3(0, 0, 0),
		  new Entity(Loader::LoadModel(ModelPath(model)), centre, glm::vec3(0, yawDegrees, 0), halfExtents, "", true)),
	  centre(centre), halfExtents(halfExtents) {
}

void Prop::Update(float dt) {
	// the box model is centred (unlike the characters): no feet offset
	entity->position = Maths::BulletToGlm(GetInterpolatedPosition());
}

// ---------------------------------------------------------------- Decoration

Decoration::Decoration(const std::string& model, glm::vec3 centre, glm::vec3 halfExtents, float yawDegrees)
	: entity(Loader::LoadModel(ModelPath(model)), centre, glm::vec3(0, yawDegrees, 0), halfExtents, "", true) {
}

void Decoration::Update(float dt) {
	time += dt;
	glm::vec4 t = baseTint;
	if (pulse > 0) {
		t.a *= 0.65f + 0.35f * std::sin(time * pulse);
	}
	entity.tint = t;
}

void Decoration::Render() {
	MasterRenderer::GetInstance().ProcessEntity(&entity);
}

// ---------------------------------------------------------------- MovingPlatform

MovingPlatform::MovingPlatform(const std::string& model, glm::vec3 from, glm::vec3 to, glm::vec3 halfExtents, float period, float phase)
	: Prop(model, from, halfExtents), from(from), to(to), period(period), time(phase * period) {
	btRigidBody* body = GetPhysicsBody();
	body->setCollisionFlags(body->getCollisionFlags() | btCollisionObject::CF_KINEMATIC_OBJECT);
	body->forceActivationState(DISABLE_DEACTIVATION);
}

void MovingPlatform::Update(float dt) {
	time += dt;
	// eases in and out at both ends (cosine), so landing on it is predictable
	float k = 0.5f - 0.5f * std::cos(time / period * 2.0f * 3.14159265f);
	glm::vec3 p = from + (to - from) * k;
	btTransform t = GetPhysicsBody()->getWorldTransform();
	btVector3 old = t.getOrigin();
	t.setOrigin(Maths::GlmToBullet(p));
	GetPhysicsBody()->setWorldTransform(t);
	GetPhysicsBody()->getMotionState()->setWorldTransform(t);
	frameDelta = t.getOrigin() - old;
	centre = p;
	entity->position = p;
}

// ---------------------------------------------------------------- Barrier

Barrier::Barrier(glm::vec3 centre, glm::vec3 halfExtents)
	: Prop("barrier", centre, halfExtents) {
	SetRaised(false);
	height = 0;
}

void Barrier::SetRaised(bool r) {
	raised = r;
	ToggleContact(r); // lowered: the player walks through
}

void Barrier::Update(float dt) {
	time += dt;
	height += (raised ? 1.0f : -1.0f) * dt * 2.5f;
	height = glm::clamp(height, 0.0f, 1.0f);
	// rises out of the ground / sinks back
	entity->scale = glm::vec3(halfExtents.x, halfExtents.y * height, halfExtents.z);
	entity->position = centre - glm::vec3(0, halfExtents.y * (1 - height), 0);
	entity->tint = glm::vec4(1.0f, 0.15f, 0.08f, 0.25f + 0.15f * std::sin(time * 6.0f));
}

void Barrier::Render() {
	if (height > 0.01f) {
		MasterRenderer::GetInstance().ProcessEntity(entity);
	}
}

// ---------------------------------------------------------------- HealingOrb

HealingOrb::HealingOrb(glm::vec3 position)
	: entity(Loader::LoadModel("models/cube/cube.dae"), position, glm::vec3(0), glm::vec3(2.2f), "", true), position(position + glm::vec3(0, 4, 0)) {
}

void HealingOrb::Update(float dt) {
	time += dt;
	Player* player = Player::GetInstance();
	glm::vec3 target = Maths::BulletToGlm(player->GetWorldPosition());
	glm::vec3 to = target - position;
	float d = glm::length(to);
	if (time > 0.6f && !player->IsDead()) {
		if (d < 8.0f) {
			player->Heal(HazardTuning::ORB_HEAL);
			remove = true;
		} else if (d < 30.0f) {
			position += to / d * std::min(d, dt * (40.0f + (30.0f - d) * 3.0f)); // drawn to the player
		}
	}
	entity.position = position + glm::vec3(0, 1.2f * std::sin(time * 3.0f), 0);
	entity.rotation = glm::vec3(0, time * 120.0f, 0);
	entity.tint = glm::vec4(0.35f, 1.0f, 0.7f, 0.85f);
	if (time > 20.0f) {
		remove = true;
	}
}

void HealingOrb::Render() {
	MasterRenderer::GetInstance().ProcessEntity(&entity);
}

// ---------------------------------------------------------------- Shrine

Shrine::Shrine(glm::vec3 position, float yawDegrees)
	: position(position),
	  light(Loader::LoadModel(ModelPath("lantern_light")), position + glm::vec3(0, 13, 0), glm::vec3(0, yawDegrees, 0), glm::vec3(2.6f, 2.4f, 2.6f), "", true) {
	auto add = [&](glm::vec3 offset, glm::vec3 half) {
		parts.emplace_back(Loader::LoadModel(ModelPath("stone_block")), position + offset, glm::vec3(0, yawDegrees, 0), half, "", true);
	};
	add(glm::vec3(0, 1, 0), glm::vec3(4.5f, 1, 4.5f)); // base
	add(glm::vec3(0, 6, 0), glm::vec3(1.4f, 4, 1.4f)); // post
	add(glm::vec3(0, 10.2f, 0), glm::vec3(3.4f, 0.6f, 3.4f)); // light platform
	add(glm::vec3(0, 16.2f, 0), glm::vec3(4.4f, 0.8f, 4.4f)); // roof
	add(glm::vec3(0, 17.8f, 0), glm::vec3(1.2f, 0.8f, 1.2f)); // finial
	// the road side: towards the street centre
	spawnPoint = glm::vec3(position.x > 0 ? position.x - 18 : position.x + 18, 8, position.z);
}

void Shrine::Update(float dt) {
	time += dt;
	if (lit) {
		float flicker = 0.85f + 0.1f * std::sin(time * 13.0f) + 0.05f * std::sin(time * 31.0f);
		light.tint = glm::vec4(1.0f, 0.75f, 0.4f, 0.55f * flicker);
	} else {
		light.tint = glm::vec4(0.05f, 0.03f, 0.03f, 0.85f); // dark until the player passes
	}
}

void Shrine::Render() {
	for (Entity& e : parts) {
		MasterRenderer::GetInstance().ProcessEntity(&e);
	}
	MasterRenderer::GetInstance().ProcessEntity(&light);
}
