/*
 * Light.h
 *
 * Directional, point and spot lights.
 */

#ifndef LIGHT_H_
#define LIGHT_H_

#include <string>

#include <glm/glm.hpp>

class Light {
public:
	glm::vec3 ambient, diffuse, specular;

	Light(glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular)
		: ambient(ambient), diffuse(diffuse), specular(specular) {}

	~Light() = default;
};

class DirectionalLight : public Light {
public:
	glm::vec3 direction;

	DirectionalLight(glm::vec3 direction, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular)
		: Light(ambient, diffuse, specular), direction(direction) {}

	~DirectionalLight() = default;
};

class PointLight : public Light {
public:
	glm::vec3 position;
	int distance;

	PointLight(glm::vec3 position, int distance, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular)
		: Light(ambient, diffuse, specular), position(position), distance(distance) {}

	~PointLight() = default;
};

class SpotLight : public Light {
public:
	glm::vec3 direction;
	int distance;
	glm::vec3 position;

	float cutOff;
	float outerCutOff;

	SpotLight(glm::vec3 position, glm::vec3 direction, int distance, float cutOff, float outerCutOff, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular)
		: Light(ambient, diffuse, specular), position(position), distance(distance), cutOff(cutOff), outerCutOff(outerCutOff), direction(direction) {}

	~SpotLight() = default;
};

#endif /* LIGHT_H_ */
