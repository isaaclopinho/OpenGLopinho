#pragma once
#include "ShaderProgram.h"
class ContrastShader : public ShaderProgram
{
public:
	
	GLuint location_offset;

	void loadOffset(float v);
	void bindAttributes() override;
	void getAllUniformLocations() override;
	ContrastShader();
	~ContrastShader();
};

