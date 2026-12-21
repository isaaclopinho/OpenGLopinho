#pragma once

#include "FlareRenderer.h"
#include "Camera.h"

class FlareManager
{
public:
	glm::vec2 CENTER_SCREEN = glm::vec2(0.5f);
	std::vector<FlareTexture> flareTextures;
	float spacing;

	FlareRenderer * renderer;

	void render(Camera camera, glm::vec3 sunWorldPos);

	void calcFlarePositions(glm::vec2 sunToCenter, glm::vec2 sunCoords);

	glm::vec2 convertToScreenSpace(glm::vec3 worldPos, glm::mat4 viewMat, glm::mat4 projectionMat);

	FlareManager(float spacing, std::vector<FlareTexture> flareTextures);
	~FlareManager();
};

