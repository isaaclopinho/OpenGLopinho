#pragma once
#include "ShaderProgram.h"
#include "Camera.h"
#include <glm/glm.hpp>


class ParticleShader : public ShaderProgram
{
public:

	GLuint location_projectionMatrix;
	GLuint location_texNumberOfRows;
	
	ParticleShader();
	~ParticleShader();
	void loadProjectionMatrix(glm::mat4 matrix);
	void bindAttributes() override;
	void loadNumberOfRows(float rows);
	void getAllUniformLocations() override;
};

