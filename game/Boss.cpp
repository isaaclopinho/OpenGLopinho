/*
 * Boss.cpp
 *
 * Author: Gabriel Mota Araújo
 */

#include "Boss.h"

#include <iostream>

#include <glm/gtx/compatibility.hpp>
#include <glm/gtx/vector_angle.hpp>

#include "../engine/VideoPlayer.h"
#include "Player.h"

Boss::Boss(float mass, PhysicsShape shape, btVector3 inertia, Entity* e)
	: PhysicsObject(mass, shape, inertia, e), shootCooldown(5) {
	hp = 1000;
	maxHP = 1000;
	GetPhysicsBody()->forceActivationState(DISABLE_DEACTIVATION);

	limitX = Player::GetInstance()->limitX;
	limitZ = Player::GetInstance()->limitZ;
}

Boss::~Boss() = default;

void Boss::ReceiveDamage(int damage) {
	hp -= damage;
	if (hp <= 0) {
		dead = true;
	}
}

void Boss::Update(float dt) {
	if (entity != nullptr) {
		entity->Update(dt);
		entity->position = Maths::BulletToGlm(GetWorldPosition());
		entity->position.y += GetScale().getY() / 4;
	}
	shootCooldown.Update(dt);
	btVector3 position = Maths::GlmToBullet(glm::lerp(Maths::BulletToGlm(GetWorldPosition()), Maths::BulletToGlm(Player::GetInstance()->GetWorldPosition()), dt * 1));
	glm::vec3 dir = Maths::BulletToGlm(Player::GetInstance()->GetWorldPosition() - GetWorldPosition());

	float ang = angle(normalize(dir), glm::vec3(0, 0, 1));

	if (GetWorldPosition().getX() >= Player::GetInstance()->GetWorldPosition().getX()) {
		ang = -angle(normalize(dir), glm::vec3(0, 0, 1));
	}

	entity->rotation = glm::vec3(entity->rotation.x, entity->rotation.y, glm::degrees(ang));

	btVector3 rotation = (Player::GetInstance()->GetWorldPosition() - GetWorldPosition()).normalized();

	if (!shootCooldown.IsInCooldown()) {
		atira = true;
		shootCooldown.Reset();
	} else {
		atira = false;
	}

	if (limitZ != glm::vec2(0, 0) && limitX != glm::vec2(0, 0)) {
		if (GetWorldPosition().z() <= limitZ.x) {
			SetPosition(btVector3(GetWorldPosition().x(), GetWorldPosition().y(), limitZ.x));
		}

		if (GetWorldPosition().z() >= limitZ.y) {
			SetPosition(btVector3(GetWorldPosition().x(), GetWorldPosition().y(), limitZ.y));
		}

		if (GetWorldPosition().x() <= limitX.x) {
			SetPosition(btVector3(limitX.x, GetWorldPosition().y(), GetWorldPosition().z()));
		}

		if (GetWorldPosition().x() >= limitX.y) {
			SetPosition(btVector3(limitX.y, GetWorldPosition().y(), GetWorldPosition().z()));
		}
	}
}

int Boss::GetHP() {
	return hp;
}

int Boss::GetMaxHP() {
	return maxHP;
}
