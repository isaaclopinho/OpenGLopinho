/*
 * ContrastShader.cpp
 */

#include "ContrastShader.h"

void ContrastShader::LoadOffset(float v) {
	ShaderProgram::LoadFloat(locationOffset, v);
}

void ContrastShader::BindAttributes() {
	BindAttribute(0, "position");
}

void ContrastShader::GetAllUniformLocations() {
	locationOffset = ShaderProgram::GetUniformLocation("offset");
}

ContrastShader::ContrastShader()
	: ShaderProgram("shaders/contrast.vs", "shaders/contrast.fs") {
	BindAttributes();
	ShaderProgram::LinkAndValidateProgram();
	GetAllUniformLocations();
}

ContrastShader::~ContrastShader() = default;
