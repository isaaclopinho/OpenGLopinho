/*
 * ShadowMapEntityRenderer.h
 *
 * Draws the entities into the shadow map.
 */

#ifndef SHADOWMAPENTITYRENDERER_H_
#define SHADOWMAPENTITYRENDERER_H_

#include <unordered_map>

#include "Entity.h"
#include "ShadowShader.h"

class ShadowMapEntityRenderer {
public:
	glm::mat4 projectionViewMatrix;
	ShadowShader* shader;

	void Render(const std::vector<Entity*>& entities);
	void BindAttributes();
	void UnbindAttributes();
	void PrepareInstance(Entity* entity);
	ShadowMapEntityRenderer(glm::mat4 projectionViewMatrix);
	~ShadowMapEntityRenderer();
};

#endif /* SHADOWMAPENTITYRENDERER_H_ */
