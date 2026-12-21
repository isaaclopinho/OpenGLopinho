/*
 * ShadowShader.h
 *
 * Shader of the shadow map pass.
 */

#ifndef SHADOWSHADER_H_
#define SHADOWSHADER_H_

#include <vector>

#include <glm/glm.hpp>

#include "Maths.h"
#include "ShaderProgram.h"

class ShadowShader : public ShaderProgram {
public:
	GLuint locationMvpMatrix;
	GLuint locationAnimated;
	int lgBones[100];

	void LoadmvpMatrix(glm::mat4 mvpMatrix);
	void LoadBoolAnimated(int value);
	void LoadBoneMatrices(const std::vector<glm::mat4>& matrices);
	void BindAttributes() override;
	void GetAllUniformLocations() override;
	ShadowShader();
	~ShadowShader();
};

#endif /* SHADOWSHADER_H_ */
