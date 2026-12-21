#pragma once
#include "ShaderProgram.h"
#include <glm/glm.hpp>
#include "Maths.h"


class SkyboxShader : public ShaderProgram
{

public:
	GLint location_projectionMatrix;
	GLint location_viewMatrix;
	GLint location_blend;
	GLint location_cubeMap;
	GLint location_cubeMap2;
	float rotation = 0;
	float rotation_speed = 1;

	void loadProjectionMatrix(glm::mat4 matrix);
	void loadViewMatrix(Camera camera);
	void bindAttributes() override;
	void LoadBlend(float b);
	void connectTextureUnits();
	void getAllUniformLocations() override;
	SkyboxShader();
	~SkyboxShader();
};

