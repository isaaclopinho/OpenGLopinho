#include "FlareManager.h"
#include "Maths.h"


void FlareManager::render(Camera camera, glm::vec3 sunWorldPos)
{
	
	glm::vec2 sunCoords = convertToScreenSpace(sunWorldPos, camera.viewMatrix, camera.projectionMatrix);


	if (sunCoords == glm::vec2(FLT_MAX, FLT_MAX))
		return;

	glm::vec2 sunToCenter = CENTER_SCREEN - sunCoords;
	float brightness = 1 - (length(sunToCenter) / 0.7f);

	if (brightness > 0) {
		calcFlarePositions(sunToCenter, sunCoords);
		renderer->render(flareTextures, brightness);
	}

}

void FlareManager::calcFlarePositions(glm::vec2 sunToCenter, glm::vec2 sunCoords)
{
	for (int i = 0; i < flareTextures.size(); i++) {
		glm::vec2 direction = sunToCenter * (i * spacing);
		glm::vec2 flarePos = sunCoords + direction;
		flareTextures[i].screenPos = flarePos;
	}

}

glm::vec2 FlareManager::convertToScreenSpace(glm::vec3 worldPos, glm::mat4 viewMat, glm::mat4 projectionMat)
{
	glm::vec4 coords = viewMat * glm::vec4(worldPos, 1);
	coords = projectionMat * coords;

	if (coords.w <= 0)
		return glm::vec2(FLT_MAX, FLT_MAX);

	float x = (coords.x / coords.w + 1.0) / 2.0f;
	float y = 1 - ((coords.y / coords.w + 1.0) / 2.0f);
	return glm::vec2(x,y);
}

FlareManager::FlareManager(float spacing, std::vector<FlareTexture> flareTextures): spacing(spacing), flareTextures(flareTextures)
{
	renderer = new FlareRenderer();
}

FlareManager::~FlareManager()
= default;
