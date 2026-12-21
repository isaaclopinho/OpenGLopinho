/*
 * Particle.h
 *
 * A single billboard particle with life time, velocity and gravity.
 */

#ifndef PARTICLE_H_
#define PARTICLE_H_

#include <glm/glm.hpp>

#include "Camera.h"
#include "ParticleTexture.h"

class Particle {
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
	Particle(ParticleTexture& texture, glm::vec3 pos, glm::vec3 vel, float gravity, float gravityEffect, float lifeLength, float rotation, float scale);
	bool Update(float dt, Camera camera);

	void UpdateTextureCoordInfo();
	void SetTextureOffset(glm::vec2 offset, int index);
	~Particle();
};

#endif /* PARTICLE_H_ */
