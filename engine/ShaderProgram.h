/*
 * ShaderProgram.h
 *
 * Base class of the shaders: compiles, links and sets uniforms.
 */

#ifndef SHADERPROGRAM_H_
#define SHADERPROGRAM_H_

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

class ShaderProgram {
public:
	void Start();
	void Stop();
	virtual void GetAllUniformLocations() = 0;
	virtual void BindAttributes() = 0;

	ShaderProgram(std::string vertexFile, std::string fragmentFile);
	virtual ~ShaderProgram(); // shaders are deleted through ShaderProgram pointers
	void ReportShaderError(const std::string& what, const std::string& log);
	GLuint LoadShader(std::string file, GLenum type);

	void BindAttribute(GLuint attribute, std::string variableName);

protected:
	std::string vertexFile, fragmentFile;
	GLuint programID;
	GLuint vertexShaderID;
	GLuint fragmentShaderID;
	std::string ReadFile(std::string file);
	void LinkAndValidateProgram();
	GLint GetUniformLocation(std::string uniformName);
	void LoadInt(GLint location, GLint value);
	void LoadFloat(GLint location, GLfloat value);
	void LoadVector4D(GLint location, glm::vec4 value);
	void LoadVector(GLint location, glm::vec3 value);
	void Load2DVector(GLint location, glm::vec2 value);
	void LoadBoolean(GLint location, GLboolean value);
	void LoadMatrix(GLint location, glm::mat4 matrix);
	// Uploads `count` matrices (identity past matrices.size()) to an array uniform
	// whose element locations are given; one GL call when they are consecutive
	void LoadMatrixArray(const int* locations, int count, const std::vector<glm::mat4>& matrices);
};

#endif /* SHADERPROGRAM_H_ */
