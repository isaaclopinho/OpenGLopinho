/*
 * ModelTexture.h
 *
 * Material of a mesh: diffuse, normal, specular and emissive maps.
 */

#ifndef MODELTEXTURE_H_
#define MODELTEXTURE_H_

#include <GL/glew.h>
#include <glm/glm.hpp>

class ModelTexture {
public:
	float shineDamper;
	float reflectivity;
	bool hasTransparency;
	bool useFakeLighting;

	int rows;

	GLuint textureID;

	ModelTexture();
	ModelTexture(GLuint textureID);
	~ModelTexture();
};

#endif /* MODELTEXTURE_H_ */
