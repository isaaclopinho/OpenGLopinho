#pragma once

#include "Fbo.h"

class ImageRenderer
{
public:

	Fbo * fbo = nullptr; // nullptr: render to the screen

	ImageRenderer(int width, int height);
	void renderQuad();
	GLuint getOutputTexture();
	void cleanUp();
	ImageRenderer();
	~ImageRenderer();
};

