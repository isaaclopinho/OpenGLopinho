/*
 * SkyboxShader.cpp
 */

#include "SkyboxShader.h"

#include <glm/gtc/matrix_access.hpp>

#include "Game.h"

SkyboxShader::SkyboxShader()
	: ShaderProgram("shaders/skybox.vs", "shaders/skybox.fs") {
	BindAttributes();
	ShaderProgram::LinkAndValidateProgram();
	GetAllUniformLocations();
}

SkyboxShader::~SkyboxShader() = default;

void SkyboxShader::LoadProjectionMatrix(glm::mat4 matrix) {
	ShaderProgram::LoadMatrix(locationProjectionMatrix, matrix);
}

void SkyboxShader::LoadViewMatrix(Camera camera) {
	glm::mat4 viewMatrix = Maths::CreateViewMatrix(camera);

	// rotation only: the sky never gets closer (glm is column-major: translation is column 3)
	viewMatrix[3][0] = 0;
	viewMatrix[3][1] = 0;
	viewMatrix[3][2] = 0;

	rotation += rotationSpeed * Game::GetInstance()->GetDeltaTime();
	viewMatrix = rotate(viewMatrix, glm::radians(rotation), glm::vec3(0, 1, 0));

	ShaderProgram::LoadMatrix(locationViewMatrix, viewMatrix);
}

void SkyboxShader::BindAttributes() {
	BindAttribute(0, "position");
}

void SkyboxShader::LoadBlend(float b) {
	ShaderProgram::LoadFloat(locationBlend, b);
}

void SkyboxShader::ConnectTextureUnits() {
	ShaderProgram::LoadInt(locationCubeMap, 0);
	ShaderProgram::LoadInt(locationCubeMap2, 1);
}

void SkyboxShader::GetAllUniformLocations() {
	locationProjectionMatrix = ShaderProgram::GetUniformLocation("projectionMatrix");
	locationViewMatrix = ShaderProgram::GetUniformLocation("viewMatrix");
	locationBlend = ShaderProgram::GetUniformLocation("blendFactor");
	locationCubeMap = ShaderProgram::GetUniformLocation("cubeMap");
	locationCubeMap2 = ShaderProgram::GetUniformLocation("cubeMap2");
}
