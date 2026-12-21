/*
 * RawModel.h
 *
 * A vertex array and its vertex count.
 */

#ifndef RAWMODEL_H_
#define RAWMODEL_H_

#include <GL/glew.h>

class RawModel {
public:
	RawModel();
	RawModel(GLuint vaoID, int vertexCount);
	~RawModel();
	GLuint vaoID;
	int vertexCount;
};

#endif /* RAWMODEL_H_ */
