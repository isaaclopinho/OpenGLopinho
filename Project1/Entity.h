#pragma once
#include <glm/glm.hpp>
#include "TexturedModel.h"
#include "Mesh.h"


class Entity
{
public:
	Mesh * mesh;
	glm::vec3 position;
	glm::vec3 rotation;
	//Animator anim;
	std::string currentAnimation;
	glm::vec3 scale;
	std::vector<glm::mat4>transforms;
	float time;
	bool loopAnimation;

	//int textureIndex;

	Entity(Mesh* m, glm::vec3 p, glm::vec3 r, glm::vec3 s, std::string startAnimation, bool loopAnimation);
	//Entity(glm::vec3 position, glm::vec3 rotation, float scale, int textureIndex); //varias textura em um obj
	~Entity();

	void Translate(glm::vec3 pos);
	void Rotate(glm::vec3 rot);
	Mesh* GetMesh();
	
	void Update(float dt);
	std::vector<glm::mat4> GetTransforms();

	void ChangeAnimation(std::string newAnimation, bool loops);
};

