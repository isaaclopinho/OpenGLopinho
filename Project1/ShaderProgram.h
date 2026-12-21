#pragma once

#include<string>
#include <GL/glew.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>


class ShaderProgram
{
public:
	void start();
	void stop();
	virtual void getAllUniformLocations() = 0;
	virtual void bindAttributes() = 0;

	ShaderProgram(std::string vertexFile, std::string fragmentFile);
	virtual ~ShaderProgram(); // shaders are deleted through ShaderProgram pointers
	void ReportShaderError(const std::string& what, const std::string& log);
	GLuint LoadShader(std::string file, GLenum type);

	void bindAttribute(GLuint attribute, std::string variableName);
protected:
	std::string vertexFile, fragmentFile;
	GLuint programID;
	GLuint vertexShaderID;
	GLuint fragmentShaderID;
	std::string ReadFile(std::string file);
	void LinkAndValidateProgram();
	GLint getUniformLocation(std::string uniformName);
	void loadInt(GLint location, GLint value);
	void loadFloat(GLint location, GLfloat value);
	void loadVector4D(GLint location, glm::vec4 value);
	void loadVector(GLint location, glm::vec3 value);
	void load2DVector(GLint location, glm::vec2 value);
	void loadBoolean(GLint location, GLboolean value);
	void loadMatrix(GLint location, glm::mat4 matrix);
	// Uploads `count` matrices (identity past matrices.size()) to an array uniform
	// whose element locations are given; one GL call when they are consecutive
	void loadMatrixArray(const int* locations, int count, const std::vector<glm::mat4>& matrices);

};

