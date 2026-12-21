/*
 * Projectile.cpp
 */

#include "Projectile.h"

#include <algorithm>

#include "../engine/Loader.h"
#include "../engine/State.h"
#include "Boss.h"
#include "Config.h"
#include "Enemy.h"
#include "Hitbox.h"
#include "Player.h"
#include "Tuning.h"

namespace {
constexpr float LIFETIME = 6.0f;
constexpr float REFLECT_SPEED_FACTOR = 1.6f;
constexpr int REFLECTED_DAMAGE_ENEMY = 40;

// the shooter, if it still exists in the current state
PhysicsObject* Alive(PhysicsObject* object) {
	if (object == nullptr) {
		return nullptr;
	}
	if (State* state = Game::GetInstance()->GetState()) {
		const auto& objects = state->GetGameObjects();
		if (std::find(objects.begin(), objects.end(), object) != objects.end() && !object->Remove()) {
			return object;
		}
	}
	return nullptr;
}
} // namespace

Projectile::Projectile(btVector3 position, btVector3 velocity, int damage, PhysicsObject* shooter)
	: PhysicsObject(10, PhysicsShape::SPHERE, position, btVector3(0, 0, 0), btVector3(3.5f, 3.5f, 3.5f), btVector3(0, 0, 0),
		  new Entity(Loader::LoadModel("models/cube/cube.dae"), Maths::BulletToGlm(position), glm::vec3(0), glm::vec3(3.0f), "", true)),
	  velocity(velocity), damage(damage), shooter(shooter) {
	ToggleContact(false);
	ToggleGravity(false);
	GetPhysicsBody()->forceActivationState(DISABLE_DEACTIVATION);
	SetVelocity(velocity);
}

void Projectile::Update(float dt) {
	age += dt;
	spin += dt * 360.0f;
	if (age > LIFETIME) {
		remove = true;
	}
	SetVelocity(velocity); // no drag, no gravity: a straight, readable path
	if (entity != nullptr) {
		entity->Update(dt);
		entity->position = Maths::BulletToGlm(GetInterpolatedPosition());
		entity->rotation = glm::vec3(spin * 0.5f, spin, 0);
		float pulse = 0.85f + 0.15f * std::sin(age * 25.0f);
		entity->scale = glm::vec3(3.0f * pulse);
		entity->tint = reflected ? glm::vec4(0.3f, 0.9f, 1.0f, 0.9f) : glm::vec4(1.0f, 0.15f, 0.7f, 0.9f);
	}
}

void Projectile::Reflect() {
	reflected = true;
	age = 0;
	float speed = velocity.length() * REFLECT_SPEED_FACTOR;
	if (PhysicsObject* target = Alive(shooter)) {
		btVector3 to = target->GetWorldPosition() + btVector3(0, 4, 0) - GetWorldPosition();
		velocity = to.normalized() * speed;
	} else {
		velocity = -velocity.normalized() * speed;
	}
	SetVelocity(velocity);
}

void Projectile::OnCollision(PhysicsObject* other) {
	if (remove || other->Is<Hitbox>() || other->Is<Projectile>()) {
		return; // the sword box reflects it (see Hitbox)
	}
	const bool solid = other->GetLayer() == Config::LAYER_FLOOR || other->GetLayer() == Config::LAYER_WALL;
	if (!reflected) {
		if (auto* player = other->As<Player>()) {
			player->LoseHP(damage, GetWorldPosition());
			remove = true;
		} else if (solid) {
			remove = true;
		}
		return;
	}
	if (auto* enemy = other->As<Enemy>()) {
		enemy->ReceiveDamage(REFLECTED_DAMAGE_ENEMY);
		remove = true;
	} else if (auto* boss = other->As<Boss>()) {
		boss->OnReflectedOrb();
		remove = true;
	} else if (solid) {
		remove = true;
	}
}
