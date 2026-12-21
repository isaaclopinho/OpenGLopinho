/*
 * ParticleShader.h
 *
 * Shader of the particles.
 */

#ifndef PARTICLESHADER_H_
#define PARTICLESHADER_H_

#include <glm/glm.hpp>

#include "Camera.h"
#include "ShaderProgram.h"

class ParticleShader : public ShaderProgram {
public:
	GLuint locationProjectionMatrix;
	GLuint locationTexNumberOfRows;

	ParticleShader();
	~ParticleShader();
	void LoadProjectionMatrix(glm::mat4 matrix);
	void BindAttributes() override;
	void LoadNumberOfRows(float rows);
	void GetAllUniformLocations() override;
};

#endif /* PARTICLESHADER_H_ */
