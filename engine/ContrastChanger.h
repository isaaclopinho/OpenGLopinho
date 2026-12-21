/*
 * ContrastChanger.h
 *
 * Post-processing pass that raises the image contrast.
 */

#ifndef CONTRASTCHANGER_H_
#define CONTRASTCHANGER_H_

#include "ContrastShader.h"
#include "ImageRenderer.h"

class ContrastChanger {
public:
	ImageRenderer* renderer;
	ContrastShader* shader;

	void Render(GLuint texture);
	void CleanUp();
	ContrastChanger();
	~ContrastChanger();
};

#endif /* CONTRASTCHANGER_H_ */
