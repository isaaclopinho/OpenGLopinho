#pragma once

#include <unordered_map>
#include "ShadowShader.h"
#include "Entity.h"


class ShadowMapEntityRenderer
{
public:

	glm::mat4 projectionViewMatrix;
	ShadowShader * shader;

	void render(const std::vector<Entity*>& entities);
	void bindAttributes();
	void unbindAttributes();
	void prepareInstance(Entity * entity);
	ShadowMapEntityRenderer(glm::mat4 projectionViewMatrix);
	~ShadowMapEntityRenderer();
};

