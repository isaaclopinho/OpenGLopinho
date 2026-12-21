/*
 * SkyboxRenderer.h
 *
 * Draws the sky cube map.
 */

#ifndef SKYBOXRENDERER_H_
#define SKYBOXRENDERER_H_

#include <unordered_map>
#include <vector>

#include "Camera.h"
#include "Loader.h"
#include "RawModel.h"
#include "SkyboxShader.h"

class SkyboxRenderer {
public:
	RawModel cube;
	int texture, nextTexture;
	SkyboxShader* shader;
	float time = 0;
	float dayCycleLength = 3600;
	SkyboxRenderer(SkyboxShader* shader, glm::mat4 proj);
	~SkyboxRenderer();
	void Render(Camera camera);
	void BindTextures();
};

#endif /* SKYBOXRENDERER_H_ */
