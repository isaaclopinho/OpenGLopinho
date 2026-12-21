/*
 * GUIShader.h
 *
 * Shader of the GUI quads.
 */

#ifndef GUISHADER_H_
#define GUISHADER_H_

#include "Camera.h"
#include "Maths.h"
#include "ShaderProgram.h"

class GUIShader : public ShaderProgram {
private:
	GLint locationTransformationMatrix;
	GLint locationConstant;

public:
	void BindAttributes() override;
	void GetAllUniformLocations() override;
	void LoadTransformationMatrix(glm::mat4 matrix);
	void LoadConstant(float constant);
	GUIShader();
	~GUIShader();
};

#endif /* GUISHADER_H_ */
