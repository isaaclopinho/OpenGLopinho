#include "ShaderProgram.h"
#include "Debug.h"
#include <algorithm>

std::string ShaderProgram::ReadFile(std::string file)
{
	std::ifstream t(file);
	// Read file into buffer
	std::stringstream buffer;
	buffer << t.rdbuf();
	// Make a std::string and fill it with the contents of buffer
	std::string fileContent = buffer.str();
	//"Abriu", file);
	return fileContent;
}

void ShaderProgram::LinkAndValidateProgram()
{
	glLinkProgram(programID);
	glValidateProgram(programID);
}

GLint ShaderProgram::getUniformLocation(std::string uniformName)
{
	GLint location = glGetUniformLocation(programID, uniformName.data());
	//uniformName, location);
	return location;
}

void ShaderProgram::loadInt(GLint location, GLint value)
{
	glUniform1i(location, value);
}

void ShaderProgram::loadFloat(GLint location, GLfloat value)
{
	glUniform1f(location, value);
}

void ShaderProgram::loadVector4D(GLint location, glm::vec4 value)
{
	glUniform4f(location, value.x, value.y, value.z, value.w);
}

void ShaderProgram::loadVector(GLint location, glm::vec3 value)
{
	glUniform3f(location, value.x, value.y, value.z);
}

void ShaderProgram::load2DVector(GLint location, glm::vec2 value)
{
	glUniform2f(location, value.x, value.y);
}

void ShaderProgram::loadBoolean(GLint location, GLboolean value)
{
	glUniform1f(location, value);
}

void ShaderProgram::loadMatrix(GLint location, glm::mat4 matrix)
{
	glUniformMatrix4fv(location, 1, false, (const float*)glm::value_ptr(matrix));
}

ShaderProgram::ShaderProgram(std::string vertexFile, std::string fragmentFile) : vertexFile(vertexFile), fragmentFile(fragmentFile){
	//"ShaderProgram Initialized");
	vertexShaderID = LoadShader(vertexFile, GL_VERTEX_SHADER);
	fragmentShaderID = LoadShader(fragmentFile, GL_FRAGMENT_SHADER);
	programID = glCreateProgram();
	glAttachShader(programID, vertexShaderID);
	glAttachShader(programID, fragmentShaderID);	

}

ShaderProgram::~ShaderProgram()
{
	stop();
	glDetachShader(programID, vertexShaderID);
	glDetachShader(programID, fragmentShaderID);
	glDeleteShader(vertexShaderID);
	glDeleteShader(fragmentShaderID);
	glDeleteProgram(programID);
}


GLuint ShaderProgram::LoadShader(std::string filename, GLenum type)
{
	std::fstream file(filename.c_str(), std::fstream::in | std::fstream::ate | std::fstream::binary);

	if (!file.is_open()) {
		//"Could not open file: " << filename);
		exit(-2);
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
		char ErrorLog[500];
		int size;
		glGetShaderInfoLog(shaderID, 500, &size, ErrorLog);
		std::cout << "Error compiling file: " << filename << std::endl << ErrorLog ;
		exit(-3);
	}

	delete[] info;

	return shaderID;
}


void ShaderProgram::start()
{
	glUseProgram(programID);
}


void ShaderProgram::stop() {
	glUseProgram(0);
}

void ShaderProgram::bindAttribute(GLuint attribute, std::string variableName)
{
	glBindAttribLocation(programID, attribute, variableName.data());
}


void ShaderProgram::loadMatrixArray(const int* locations, int count, const std::vector<glm::mat4>& matrices)
{
	static std::vector<glm::mat4> padded;
	padded.assign(matrices.begin(), matrices.begin() + std::min<size_t>(matrices.size(), count));
	padded.resize(count, glm::mat4(1.f));

	bool consecutive = true;
	for (int i = 1; i < count && consecutive; i++)
		consecutive = locations[i] == locations[0] + i;
	if (consecutive) {
		glUniformMatrix4fv(locations[0], count, GL_FALSE, glm::value_ptr(padded[0]));
	} else {
		for (int i = 0; i < count; i++)
			glUniformMatrix4fv(locations[i], 1, GL_FALSE, glm::value_ptr(padded[i]));
	}
}
