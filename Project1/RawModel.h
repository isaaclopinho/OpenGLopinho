#pragma once
#include <GL/glew.h>


class RawModel
{
public:
	RawModel();
	RawModel(GLuint vaoID, int vertexCount);
	~RawModel();
	GLuint vaoID;
	int vertexCount;
};

