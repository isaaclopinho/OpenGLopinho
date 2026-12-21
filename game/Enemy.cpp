/*
 * Enemy.cpp
 */

#include "Enemy.h"

#include <glm/gtx/compatibility.hpp>
#include <glm/gtx/vector_angle.hpp>

#include "Player.h"

#define ATTCD 2

Enemy::Enemy(float mass, PhysicsShape shape, btVector3 inertia, Entity* e)
	: PhysicsObject(mass, shape, inertia, e), invulnerableTimer(1), walkCooldown(2), attackCooldown(2), attackAnimation(0) {
	GetPhysicsBody()->forceActivationState(DISABLE_DEACTIVATION);
	health = 1;

	limitX = Player::GetInstance()->limitX;
	limitZ = Player::GetInstance()->limitZ;

	currentState = EnemyStates::IDLE;
}
Enemy::~Enemy() = default;

void Enemy::Update(float dt) {
	PhysicsObject::Update(dt);
	invulnerableTimer.Update(dt);
	attackAnimation.Update(dt);

	if (!attackAnimation.IsInCooldown()) {
		if (entity->currentAnimation == "AttackDuplo") {
			entity->ChangeAnimation("IdleRight", true);
		}
	}

	switch (currentState) {
	case EnemyStates::IDLE:
		if (PlayerNearby() == true) {
			currentState = EnemyStates::WALKING;
			attackCooldown.SetCooldown(ATTCD);
			attackCooldown.Reset();
		}
		break;
	case EnemyStates::WALKING:
		if (PlayerNearby() == false) {
			currentState = EnemyStates::IDLE;
			walkCooldown.SetCooldown(0);
		} else if (!walkCooldown.IsInCooldown()) {
			attackCooldown.Update(dt);
			//                     if (entity->currentAnimation != "IdleRight") {
			//
			if (!attackCooldown.IsInCooldown()) {
				currentState = EnemyStates::ATTACKING;
				attackCooldown.SetCooldown(1);
				attackCooldown.Reset();
			} else {
				btVector3 position = Maths::GlmToBullet(glm::lerp(Maths::BulletToGlm(GetWorldPosition()), Maths::BulletToGlm(Player::GetInstance()->GetWorldPosition()), dt * 1));
				glm::vec3 dir = Maths::BulletToGlm(Player::GetInstance()->GetWorldPosition() - GetWorldPosition());

				float ang = angle(normalize(dir), glm::vec3(0, 0, 1));

				if (GetWorldPosition().getX() >= Player::GetInstance()->GetWorldPosition().getX()) {
					ang = -angle(normalize(dir), glm::vec3(0, 0, 1));
				}

				entity->rotation = glm::vec3(entity->rotation.x, entity->rotation.y, glm::degrees(ang));

				btVector3 rotation = (Player::GetInstance()->GetWorldPosition() - GetWorldPosition()).normalized();
				if (entity->currentAnimation != "Walk") {
					entity->ChangeAnimation("Walk", true);
				}

				this->SetPosition(position);
			}
		}
		if (walkCooldown.IsInCooldown()) {
			walkCooldown.Update(dt);
		}
		break;
	case EnemyStates::ATTACKING:

		attackCooldown.Update(dt);
		if (!attackCooldown.IsInCooldown()) {
			entity->ChangeAnimation("AttackDuplo", false);
			attackAnimation.SetCooldown(entity->mesh->animationMap["AttackDuplo"]->mDuration * entity->mesh->animationMap["AttackDuplo"]->mTicksPerSecond);
			attackAnimation.Reset();
			btVector3 dir = (Player::GetInstance()->GetWorldPosition() - GetWorldPosition()).normalized();
			ApplyForce(dir * 2000);
			walkCooldown.SetCooldown(2);
			currentState = EnemyStates::WALKING;
			attackCooldown.SetCooldown(3);
		}
		/*
		 CHANGE ANIMATION AND MAKE ENEMY CHARGE AT PLAYER
		 */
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

bool Enemy::PlayerNearby() {
	btScalar dist = (Player::GetInstance()->GetWorldPosition() - GetWorldPosition()).norm();
	return dist <= 100;
}

void Enemy::ReceiveDamage(int damage) {
	if (!invulnerableTimer.IsInCooldown()) {
		health -= damage;
		if (health > 0) {
			Player* p = Player::GetInstance();
			printf("apanhou\n");
			btVector3 direcao = (GetWorldPosition() - p->GetWorldPosition()).normalized();

			direcao *= btVector3(1, 4, 1);

			ApplyForce(direcao * 3000);
			invulnerableTimer.Reset(); // start();
		} else {
			this->remove = true;
		}
	}
}
