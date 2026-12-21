/*
 * GUITexture.cpp
 */

#include "GUITexture.h"

GUITexture::GUITexture(GLuint textureID, glm::vec2 pos, glm::vec2 scale, float constant)
	: textureID(textureID), position(pos), scale(scale), constant(constant) {
}

GUITexture::~GUITexture() = default;
