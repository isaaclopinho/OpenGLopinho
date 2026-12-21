/*
 * ShadowMapEntityRenderer.cpp
 */

#include "ShadowMapEntityRenderer.h"

void ShadowMapEntityRenderer::Render(const std::vector<Entity*>& entities) {
	shader->Start();

	BindAttributes();

	for (auto entity : entities) {
		// skip what can't cast into the shadow map: bounding sphere vs the light's ortho box
		// (in clip space x and y are within [-1, 1]; ortho keeps sizes, so scale the radius
		// by the projection's x/y scale)
		const glm::vec4 c = projectionViewMatrix * glm::vec4(entity->position, 1.0f);
		const float maxScale = std::max(std::abs(entity->scale.x), std::max(std::abs(entity->scale.y), std::abs(entity->scale.z)));
		const float radius = entity->GetMesh()->boundingRadius * maxScale;
		const float rx = radius * glm::length(glm::vec3(projectionViewMatrix[0][0], projectionViewMatrix[1][0], projectionViewMatrix[2][0]));
		const float ry = radius * glm::length(glm::vec3(projectionViewMatrix[0][1], projectionViewMatrix[1][1], projectionViewMatrix[2][1]));
		if (std::abs(c.x) > 1.0f + rx || std::abs(c.y) > 1.0f + ry) {
			continue;
		}

		PrepareInstance(entity);

		entity->GetMesh()->Render();
	}

	UnbindAttributes();
	shader->Stop();
}

void ShadowMapEntityRenderer::BindAttributes() {
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(3);
	glEnableVertexAttribArray(4);
}

void ShadowMapEntityRenderer::UnbindAttributes() {
	glDisableVertexAttribArray(0);
	glDisableVertexAttribArray(3);
	glDisableVertexAttribArray(4);
	glBindVertexArray(0);
}

void ShadowMapEntityRenderer::PrepareInstance(Entity* entity) {
	glm::mat4 modelMatrix = Maths::CreateTransformationMatrix(entity->position, entity->rotation, entity->scale);
	glm::mat4 mvpMatrix = projectionViewMatrix * modelMatrix;
	shader->LoadmvpMatrix(mvpMatrix);
	shader->LoadBoolAnimated(entity->GetMesh()->animated);
	if (entity->GetMesh()->animated) {
		shader->LoadBoneMatrices(entity->transforms);
	}
}

ShadowMapEntityRenderer::ShadowMapEntityRenderer(glm::mat4 projectionViewMatrix)
	: projectionViewMatrix(projectionViewMatrix) {
	shader = new ShadowShader();
}

ShadowMapEntityRenderer::~ShadowMapEntityRenderer() = default;
