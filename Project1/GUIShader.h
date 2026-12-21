#pragma once
#include "ShaderProgram.h"
#include "Camera.h"
#include "Maths.h"


class GUIShader :
	public ShaderProgram
{
private:
	GLint location_transformationMatrix;
	GLint location_constant;
public:
	void bindAttributes() override;
	void getAllUniformLocations() override;	
	void loadTransformationMatrix(glm::mat4 matrix);
	void loadConstant(float constant);
	GUIShader();
	~GUIShader();
};

