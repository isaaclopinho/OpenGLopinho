#pragma once
#include <glm/glm.hpp>
#include <string>
#include "Debug.h"


class Light
{
public:
	glm::vec3 ambient, diffuse, specular;

	Light(glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular) : 
		ambient(ambient), diffuse(diffuse), specular(specular) {}

	~Light() = default;

	virtual bool isType(std::string type) = 0;

};


class DirectionalLight : public Light
{
public:
	glm::vec3 direction;

	DirectionalLight(glm::vec3 direction, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular) :
		Light(ambient, diffuse, specular), direction(direction) {}

	bool isType(std::string type) override { return type == "DirectionalLight"; }

	~DirectionalLight() = default;
};

class PointLight : public Light
{
public:
	glm::vec3 position;
	int distance;

	PointLight(glm::vec3 position, int distance, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular) :
		Light(ambient, diffuse, specular), position(position), distance(distance) {}

	bool isType(std::string type) override { return type == "PointLight"; }


	~PointLight() = default;
};


class SpotLight : public Light
{
public:
	glm::vec3 direction;
	int distance;
	glm::vec3 position;

	float cutOff;
	float outerCutOff;

	SpotLight(glm::vec3 position, glm::vec3 direction, int distance, float cutOff, float outerCutOff, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular) :
	Light(ambient, diffuse, specular), position(position), distance(distance), cutOff(cutOff), outerCutOff(outerCutOff), direction(direction) {}

	bool isType(std::string type) override { return type == "SpotLight"; }

	~SpotLight() = default;

};
