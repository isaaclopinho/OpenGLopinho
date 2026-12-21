/*
 * ParticleShader.cpp
 */

#include "ParticleShader.h"

ParticleShader::ParticleShader()
	: ShaderProgram("shaders/particle.vs", "shaders/particle.fs") {
	BindAttributes();
	ShaderProgram::LinkAndValidateProgram();
	GetAllUniformLocations();
}

ParticleShader::~ParticleShader() = default;

void ParticleShader::LoadProjectionMatrix(glm::mat4 matrix) {
	ShaderProgram::LoadMatrix(locationProjectionMatrix, matrix);
}

void ParticleShader::BindAttributes() {
	BindAttribute(0, "position");
	BindAttribute(1, "modelViewMatrix");
	BindAttribute(5, "texOffsets");
	BindAttribute(6, "blendFactor");
}

void ParticleShader::LoadNumberOfRows(float rows) {
	ShaderProgram::LoadFloat(locationTexNumberOfRows, rows);
}

void ParticleShader::GetAllUniformLocations() {
	locationProjectionMatrix = ShaderProgram::GetUniformLocation("projectionMatrix");
	locationTexNumberOfRows = ShaderProgram::GetUniformLocation("numberOfRows");
}
