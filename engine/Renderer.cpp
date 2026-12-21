/*
 * Renderer.cpp
 */

#include "Renderer.h"

#include "Maths.h"

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//}*/
//
//	if (mesh->type == IMesh::TYPE::STATIC) {
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//	}*/
//
//
//
//
//
//	for (int i = 0; i < 4; i++) {
//
//
//
//
//	for (auto entity : entities) {
//
//
//
//
//	if (entity->GetMesh()->type == IMesh::TYPE::STATIC) {
//
//
//
//
//
//
//
//
//
//	}*/
//
//
//
//
//
//
///*
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// for (auto i = entities.begin(); i != entities.end(); i++) {
//
//
// for (int j = 0; j < i->second.size(); j++) {
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// for (auto rm : rawModels) {
//
//
//
//
//
// for (int i = 0; i < node->GetChildren().size(); i++) {
Renderer::Renderer(AnimatedShader* shader, glm::mat4 projectionMatrix)
	: shader(shader) {
	shader->Start();
	shader->LoadProjectionMatrix(projectionMatrix);
	shader->ConnectMaps();
	shader->Stop();
}

void Renderer::Render(std::vector<Entity*> entities) {
	BindAttributes();

	for (auto entity : entities) {
		PrepareInstance(entity);
		entity->GetMesh()->Render();
	}

	UnbindAttributes();
}

void Renderer::BindAttributes() {
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);
	glEnableVertexAttribArray(2);
	glEnableVertexAttribArray(3);
	glEnableVertexAttribArray(4);
}

void Renderer::UnbindAttributes() {
	glDisableVertexAttribArray(0);
	glDisableVertexAttribArray(1);
	glDisableVertexAttribArray(2);
	glDisableVertexAttribArray(3);
	glDisableVertexAttribArray(4);
	glBindVertexArray(0);
}

void Renderer::PrepareInstance(Entity* go) {
	glm::mat4 transformationMatrix = Maths::CreateTransformationMatrix(go->position, go->rotation, go->scale);
	shader->LoadTransformationMatrix(transformationMatrix);
	shader->LoadNormalMatrix(glm::transpose(glm::inverse(glm::mat3(transformationMatrix))));
	// characters (animated meshes) cast shadows but don't receive them: with the near-vertical
	// sun their own self-shadowing turned them almost black (the boss level has no ambient light)
	shader->LoadReceiveShadows(!go->GetMesh()->animated);
	shader->LoadBoolAnimated(go->GetMesh()->animated);
	shader->LoadTint(go->tint);
	if (go->GetMesh()->animated) {
		shader->LoadBoneMatrices(go->transforms);
	}
}
