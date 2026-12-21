#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>



class FlareTexture
{
public:

	GLuint texture;
	float scale;

	glm::vec2 screenPos;

	FlareTexture(GLuint texture, float scale);
	~FlareTexture();
};

