/*
 * ContrastShader.h
 *
 * Shader of the contrast post-processing pass.
 */

#ifndef CONTRASTSHADER_H_
#define CONTRASTSHADER_H_

#include "ShaderProgram.h"

class ContrastShader : public ShaderProgram {
public:
	GLuint locationOffset;

	void LoadOffset(float v);
	void BindAttributes() override;
	void GetAllUniformLocations() override;
	ContrastShader();
	~ContrastShader();
};

#endif /* CONTRASTSHADER_H_ */
