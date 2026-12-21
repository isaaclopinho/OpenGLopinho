/*
 * ParticleTexture.cpp
 */

#include "ParticleTexture.h"

ParticleTexture::ParticleTexture(int textureID, int numberOfRows, bool isAddictive)
	: textureID(textureID), numberOfRows(numberOfRows), isAddictive(isAddictive) {
}

ParticleTexture::~ParticleTexture() = default;
