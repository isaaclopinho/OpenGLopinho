/*
 * ShaderProgram.cpp
 */

#include "ShaderProgram.h"

#include <algorithm>

#include <SDL.h>

#include "Resources.h"

std::string ShaderProgram::ReadFile(std::string file) {
	std::ifstream t(file);
	// Read file into buffer
	std::stringstream buffer;
	buffer << t.rdbuf();
	// Make a std::string and fill it with the contents of buffer
	std::string fileContent = buffer.str();
	return fileContent;
}

void ShaderProgram::LinkAndValidateProgram() {
	glLinkProgram(programID);
	GLint linked = GL_FALSE;
	glGetProgramiv(programID, GL_LINK_STATUS, &linked);
	if (linked == GL_FALSE) {
		char log[1024] = {};
		glGetProgramInfoLog(programID, sizeof(log), nullptr, log);
		ReportShaderError("Could not link shaders " + vertexFile + " + " + fragmentFile, log);
	}
}

GLint ShaderProgram::GetUniformLocation(std::string uniformName) {
	GLint location = glGetUniformLocation(programID, uniformName.data());
	return location;
}

void ShaderProgram::LoadInt(GLint location, GLint value) {
	glUniform1i(location, value);
}

void ShaderProgram::LoadFloat(GLint location, GLfloat value) {
	glUniform1f(location, value);
}

void ShaderProgram::LoadVector4D(GLint location, glm::vec4 value) {
	glUniform4f(location, value.x, value.y, value.z, value.w);
}

void ShaderProgram::LoadVector(GLint location, glm::vec3 value) {
	glUniform3f(location, value.x, value.y, value.z);
}

void ShaderProgram::Load2DVector(GLint location, glm::vec2 value) {
	glUniform2f(location, value.x, value.y);
}

void ShaderProgram::LoadBoolean(GLint location, GLboolean value) {
	glUniform1f(location, value);
}

void ShaderProgram::LoadMatrix(GLint location, glm::mat4 matrix) {
	glUniformMatrix4fv(location, 1, false, (const float*)glm::value_ptr(matrix));
}

ShaderProgram::ShaderProgram(std::string vertexFile, std::string fragmentFile)
	: vertexFile(vertexFile), fragmentFile(fragmentFile) {
	vertexShaderID = LoadShader(vertexFile, GL_VERTEX_SHADER);
	fragmentShaderID = LoadShader(fragmentFile, GL_FRAGMENT_SHADER);
	programID = glCreateProgram();
	glAttachShader(programID, vertexShaderID);
	glAttachShader(programID, fragmentShaderID);
}

ShaderProgram::~ShaderProgram() {
	Stop();
	glDetachShader(programID, vertexShaderID);
	glDetachShader(programID, fragmentShaderID);
	glDeleteShader(vertexShaderID);
	glDeleteShader(fragmentShaderID);
	glDeleteProgram(programID);
}

// A broken shader no longer quits the game (it used to call exit): report it once and go on
void ShaderProgram::ReportShaderError(const std::string& what, const std::string& log) {
	std::cerr << what << std::endl
			  << log << std::endl;
	static bool shown = false;
	if (!shown) {
		shown = true;
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Shogun", (what + "\n\n" + log).c_str(), nullptr);
	}
}

GLuint ShaderProgram::LoadShader(std::string filename, GLenum type) {
	std::fstream file(Resources::Path(filename).c_str(), std::fstream::in | std::fstream::ate | std::fstream::binary);

	if (!file.is_open()) {
		ReportShaderError("Could not open shader " + filename, "");
		return glCreateShader(type); // empty: the program fails to link and draws nothing
	}

	int filesize = file.tellg();

	file.seekg(0, std::ios::beg);

	GLchar* info;

	info = new GLchar[filesize];

	file.read(info, filesize);

	GLuint shaderID = glCreateShader(type);
	glShaderSource(shaderID, 1, &info, &filesize);
	glCompileShader(shaderID);

	GLint param;

	glGetShaderiv(shaderID, GL_COMPILE_STATUS, &param);

	if (param == GL_FALSE) {
		char errorLog[1024] = {};
		glGetShaderInfoLog(shaderID, sizeof(errorLog), nullptr, errorLog);
		ReportShaderError("Could not compile shader " + filename, errorLog);
	}

	delete[] info;

	return shaderID;
}

void ShaderProgram::Start() {
	glUseProgram(programID);
}

void ShaderProgram::Stop() {
	glUseProgram(0);
}

void ShaderProgram::BindAttribute(GLuint attribute, std::string variableName) {
	glBindAttribLocation(programID, attribute, variableName.data());
}

void ShaderProgram::LoadMatrixArray(const int* locations, int count, const std::vector<glm::mat4>& matrices) {
	static std::vector<glm::mat4> padded;
	padded.assign(matrices.begin(), matrices.begin() + std::min<size_t>(matrices.size(), count));
	padded.resize(count, glm::mat4(1.f));

	bool consecutive = true;
	for (int i = 1; i < count && consecutive; i++) {
		consecutive = locations[i] == locations[0] + i;
	}
	if (consecutive) {
		glUniformMatrix4fv(locations[0], count, GL_FALSE, glm::value_ptr(padded[0]));
	} else {
		for (int i = 0; i < count; i++) {
			glUniformMatrix4fv(locations[i], 1, GL_FALSE, glm::value_ptr(padded[i]));
		}
	}
}
