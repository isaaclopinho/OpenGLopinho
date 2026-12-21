#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

class GUITexture
{
public:
	GLuint textureID;
	glm::vec2 position, scale;
	float constant;
	GUITexture(GLuint textureID, glm::vec2 pos, glm::vec2 scale, float constant = 1);
	~GUITexture();
};

