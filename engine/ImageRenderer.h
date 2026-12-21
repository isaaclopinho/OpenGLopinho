/*
 * ImageRenderer.h
 *
 * Draws a texture to the screen or to a framebuffer (post-processing step).
 */

#ifndef IMAGERENDERER_H_
#define IMAGERENDERER_H_

#include "Fbo.h"

class ImageRenderer {
public:
	Fbo* fbo = nullptr; // nullptr: render to the screen

	ImageRenderer(int width, int height);
	void RenderQuad();
	GLuint GetOutputTexture();
	void CleanUp();
	ImageRenderer();
	~ImageRenderer();
};

#endif /* IMAGERENDERER_H_ */
