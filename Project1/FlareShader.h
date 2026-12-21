#pragma once
#include "ShaderProgram.h"
#include <glm/glm.hpp>
#include "Maths.h"
#include <vector>


class FlareShader :
	public ShaderProgram
{
public:
	GLuint location_brightness;
	GLuint location_transform;
	GLuint location_flareTexture;
	
	void connectMaps();
	void loadBrightness(float bright);
	void loadTransform(glm::vec4 transform);
	void bindAttributes() override;
	void getAllUniformLocations() override;
	FlareShader();
	~FlareShader();
};

