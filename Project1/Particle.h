#pragma once
#include <glm/glm.hpp>
#include "ParticleTexture.h"
#include "Camera.h"
#include "PoolObject.h"

class Particle : public PoolObject
{
public:
	glm::vec3 position;
	glm::vec3 velocity;
	float gravityEffect;
	float gravity;
	float lifeLength;
	float rotation;
	float scale;
	float elapsedTime = 0;
	ParticleTexture texture;
	float distance;
	glm::vec2 texOffset1;
	glm::vec2 texOffset2;
	float blend;
	Particle();
	Particle(ParticleTexture &texture, glm::vec3 pos, glm::vec3 vel, float gravity, float gravityEffect, float lifeLength, float rotation, float scale);
	bool Update(float dt, Camera camera);

	PoolObject *clone() const override;
	void reset() override;

	void UpdateTextureCoordInfo();
	void setTextureOffset(glm::vec2 offset, int index);
	~Particle();

};

