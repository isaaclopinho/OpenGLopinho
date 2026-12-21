#pragma once
#include "ShaderProgram.h"
#include <glm/glm.hpp>
#include "Maths.h"
#include <vector>


class ShadowShader :
	public ShaderProgram
{
public:
	GLuint location_mvpMatrix;
	GLuint location_animated;
	int lgBones[100];

	void loadmvpMatrix(glm::mat4 mvpMatrix);
	void LoadBoolAnimated(int value);
	void LoadBoneMatrices(const std::vector<glm::mat4>& matrices);
	void bindAttributes() override;
	void getAllUniformLocations() override;
	ShadowShader();
	~ShadowShader();
};

