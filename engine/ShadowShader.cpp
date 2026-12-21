/*
 * ShadowShader.cpp
 */

#include "ShadowShader.h"

void ShadowShader::LoadmvpMatrix(glm::mat4 mvpMatrix) {
	ShaderProgram::LoadMatrix(locationMvpMatrix, mvpMatrix);
}

void ShadowShader::BindAttributes() {
	BindAttribute(0, "in_position");
	BindAttribute(1, "aTexCoords");
	BindAttribute(2, "aNormal");
	BindAttribute(3, "BoneIDs");
	BindAttribute(4, "pesos");
}

void ShadowShader::LoadBoneMatrices(const std::vector<glm::mat4>& matrices) {
	LoadMatrixArray(lgBones, 100, matrices);
}

void ShadowShader::GetAllUniformLocations() {
	locationMvpMatrix = ShaderProgram::GetUniformLocation("mvpMatrix");
	locationAnimated = ShaderProgram::GetUniformLocation("animated");

	for (int i = 0; i < 100; i++) {
		std::ostringstream local;

		local << "gBones[" << i << "]";
		lgBones[i] = ShaderProgram::GetUniformLocation(local.str());
	}
}

ShadowShader::ShadowShader()
	: ShaderProgram("shaders/shadow.vs", "shaders/shadow.fs") {
	BindAttributes();
	ShaderProgram::LinkAndValidateProgram();
	GetAllUniformLocations();
}

void ShadowShader::LoadBoolAnimated(int value) {
	LoadInt(locationAnimated, value);
}

ShadowShader::~ShadowShader() = default;
