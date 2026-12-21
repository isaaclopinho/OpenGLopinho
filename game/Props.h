/*
 * Props.h
 *
 * The level's building blocks, made of the generated box models (tools/make_props.py):
 * solid boxes (crates, stone, torii pillars, plasma floor), decorations, moving platforms,
 * the arenas' energy barriers, healing orbs and the shrines (checkpoints).
 */

#ifndef GAME_PROPS_H_
#define GAME_PROPS_H_

#include <string>
#include <vector>

#include "../engine/GameObject.h"
#include "../engine/PhysicsObject.h"

// A solid box: centre and half extents in world units. Its model is the unit box of
// models/<model>/<model>.dae, stretched to the size.
class Prop : public PhysicsObject {
public:
	Prop(const std::string& model, glm::vec3 centre, glm::vec3 halfExtents, float yawDegrees = 0);
	void Update(float dt) override;

	glm::vec3 Centre() const { return centre; }
	glm::vec3 HalfExtents() const { return halfExtents; }
	// Top of the box (where things stand)
	float Top() const { return centre.y + halfExtents.y; }

protected:
	glm::vec3 centre;
	glm::vec3 halfExtents;
};

// A box without collision (torii beams, lantern lights, ...)
class Decoration : public GameObject {
public:
	Decoration(const std::string& model, glm::vec3 centre, glm::vec3 halfExtents, float yawDegrees = 0);
	void Update(float dt) override;
	void Render() override;

	Entity entity;
	glm::vec4 baseTint = glm::vec4(0);
	float pulse = 0; // > 0: the tint breathes at this rate (radians/s)

private:
	float time = 0;
};

// Moves back and forth between two points (smoothly), carrying the player standing on it
class MovingPlatform : public Prop {
public:
	MovingPlatform(const std::string& model, glm::vec3 from, glm::vec3 to, glm::vec3 halfExtents, float period, float phase = 0);
	void Update(float dt) override;
	// How far it moved this frame (the player moves along by the same amount)
	btVector3 FrameDelta() const { return frameDelta; }

private:
	glm::vec3 from, to;
	float period, time;
	btVector3 frameDelta = btVector3(0, 0, 0);
};

// The red energy wall that closes an arena while its waves last
class Barrier : public Prop {
public:
	Barrier(glm::vec3 centre, glm::vec3 halfExtents);
	void Update(float dt) override;
	void Render() override;
	void SetRaised(bool raised);
	bool IsRaised() const { return raised; }

private:
	bool raised = false;
	float height = 0; // 0 lowered .. 1 raised (animated)
	float time = 0;
};

// Floating spirit orb dropped by fallen enemies: restores health when touched
class HealingOrb : public GameObject {
public:
	explicit HealingOrb(glm::vec3 position);
	void Update(float dt) override;
	void Render() override;

	Entity entity;

private:
	glm::vec3 position;
	float time = 0;
};

// Stone lantern by the road: lit when the player passes, the player rises there after falling
class Shrine : public GameObject {
public:
	Shrine(glm::vec3 position, float yawDegrees);
	void Update(float dt) override;
	void Render() override;

	glm::vec3 Position() const { return position; }
	// Where the player rises (in front of the lantern, on the road)
	glm::vec3 SpawnPoint() const { return spawnPoint; }
	bool IsLit() const { return lit; }
	void Light() { lit = true; }

private:
	glm::vec3 position, spawnPoint;
	std::vector<Entity> parts;
	Entity light;
	bool lit = false;
	float time = 0;
};

#endif /* GAME_PROPS_H_ */
