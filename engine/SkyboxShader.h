/*
 * SkyboxShader.h
 *
 * Shader of the skybox.
 */

#ifndef SKYBOXSHADER_H_
#define SKYBOXSHADER_H_

#include <glm/glm.hpp>

#include "Maths.h"
#include "ShaderProgram.h"

class SkyboxShader : public ShaderProgram {
public:
	GLint locationProjectionMatrix;
	GLint locationViewMatrix;
	GLint locationBlend;
	GLint locationCubeMap;
	GLint locationCubeMap2;
	float rotation = 0;
	float rotationSpeed = 1;

	void LoadProjectionMatrix(glm::mat4 matrix);
	void LoadViewMatrix(Camera camera);
	void BindAttributes() override;
	void LoadBlend(float b);
	void ConnectTextureUnits();
	void GetAllUniformLocations() override;
	SkyboxShader();
	~SkyboxShader();
};

#endif /* SKYBOXSHADER_H_ */
