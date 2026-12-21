/*
 * Entity.h
 *
 * A model placed in the world: position, rotation, scale and current animation.
 */

#ifndef ENTITY_H_
#define ENTITY_H_

#include <glm/glm.hpp>

#include "Mesh.h"

class Entity {
public:
	Mesh* mesh;
	glm::vec3 position;
	glm::vec3 rotation;
	std::string currentAnimation;
	glm::vec3 scale;
	std::vector<glm::mat4> transforms;
	float time;
	bool loopAnimation;

	Entity(Mesh* m, glm::vec3 p, glm::vec3 r, glm::vec3 s, std::string startAnimation, bool loopAnimation);
	~Entity();

	void Translate(glm::vec3 pos);
	void Rotate(glm::vec3 rot);
	Mesh* GetMesh();

	void Update(float dt);
	std::vector<glm::mat4> GetTransforms();

	// blendDuration > 0 cross-fades from the current animation over that many seconds
	void ChangeAnimation(std::string newAnimation, bool loops, float blendDuration = 0.0f);

	float playbackSpeed = 1.0f; // multiplies dt for the current animation
	// Mixed over the lit colour: rgb = colour, a = amount (hit flashes, attack warnings)
	glm::vec4 tint = glm::vec4(0);
	bool visible = true;
	float AnimationDuration() const; // current animation, in seconds (0 if none)
	float NormalizedTime() const; // progress through the current animation, 0..1
	bool AnimationFinished() const; // a non-looping animation reached its end

private:
	// cross-fade state
	std::string previousAnimation;
	float previousTime = 0, previousSpeed = 1;
	bool previousLoop = true;
	float blendElapsed = 0, blendDuration = 0;
	std::vector<glm::mat4> previousTransforms;
};

#endif /* ENTITY_H_ */
