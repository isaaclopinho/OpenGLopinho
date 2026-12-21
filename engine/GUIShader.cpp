/*
 * GUIShader.cpp
 */

#include "GUIShader.h"

GUIShader::GUIShader()
	: ShaderProgram("shaders/gui.vs", "shaders/gui.fs") {
	BindAttributes();
	ShaderProgram::LinkAndValidateProgram();
	GetAllUniformLocations();
}

GUIShader::~GUIShader() = default;

void GUIShader::BindAttributes() {
	BindAttribute(0, "position");
}

void GUIShader::GetAllUniformLocations() {
	locationTransformationMatrix = ShaderProgram::GetUniformLocation("transformationMatrix");
	locationConstant = ShaderProgram::GetUniformLocation("constant");
}

void GUIShader::LoadTransformationMatrix(glm::mat4 matrix) {
	ShaderProgram::LoadMatrix(locationTransformationMatrix, matrix);
}

void GUIShader::LoadConstant(float constant) {
	ShaderProgram::LoadFloat(locationConstant, constant);
}
