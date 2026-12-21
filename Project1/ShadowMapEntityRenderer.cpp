#include "ShadowMapEntityRenderer.h"


void ShadowMapEntityRenderer::render(std::vector<Entity*> entities)
{
	shader->start();

	bindAttributes();

	for (auto entity : entities) {
		prepareInstance(entity);

		entity->GetMesh()->Render();
	}
	
	unbindAttributes();
	shader->stop();
}


void ShadowMapEntityRenderer::bindAttributes()
{
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(3);
	glEnableVertexAttribArray(4);
}

void ShadowMapEntityRenderer::unbindAttributes()
{
	glDisableVertexAttribArray(0);
	glDisableVertexAttribArray(3);
	glDisableVertexAttribArray(4);
	glBindVertexArray(0);
}

void ShadowMapEntityRenderer::prepareInstance(Entity * entity)
{
	glm::mat4 modelMatrix = Maths::createTransformationMatrix(entity->position, entity->rotation, entity->scale);
	glm::mat4 mvpMatrix = projectionViewMatrix * modelMatrix;
	shader->loadmvpMatrix(mvpMatrix);
	shader->LoadBoolAnimated(entity->GetMesh()->animated);
	if (entity->GetMesh()->animated)
		shader->LoadBoneMatrices(entity->transforms);
}

ShadowMapEntityRenderer::ShadowMapEntityRenderer(glm::mat4 projectionViewMatrix) : projectionViewMatrix(projectionViewMatrix)
{
	shader = new ShadowShader();
}

ShadowMapEntityRenderer::~ShadowMapEntityRenderer()
= default;
