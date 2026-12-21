#include "ShadowShader.h"


void ShadowShader::loadmvpMatrix(glm::mat4 mvpMatrix)
{
	ShaderProgram::loadMatrix(location_mvpMatrix, mvpMatrix);
}


void ShadowShader::bindAttributes()
{
	bindAttribute(0, "in_position");
	bindAttribute(1, "aTexCoords");
	bindAttribute(2, "aNormal");
	bindAttribute(3, "BoneIDs");
	bindAttribute(4, "pesos");
}


void ShadowShader::LoadBoneMatrices(const std::vector<glm::mat4>& matrices) {
	loadMatrixArray(lgBones, 100, matrices);
}

void ShadowShader::getAllUniformLocations()
{
	location_mvpMatrix = ShaderProgram::getUniformLocation("mvpMatrix");
	location_animated = ShaderProgram::getUniformLocation("animated");

	for (int i = 0; i < 100; i++) {
		std::ostringstream local;

		local << "gBones[" << i << "]";
		lgBones[i] = ShaderProgram::getUniformLocation(local.str());
	}
}


ShadowShader::ShadowShader() : ShaderProgram("shaders//shadow.vs", "shaders//shadow.fs")
{
	bindAttributes();
	ShaderProgram::LinkAndValidateProgram();
	getAllUniformLocations();
}


void ShadowShader::LoadBoolAnimated(int value)
{
	loadInt(location_animated, value);
}

ShadowShader::~ShadowShader()
= default;
