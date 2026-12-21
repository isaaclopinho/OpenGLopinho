/*
 * ImageRenderer.cpp
 */

#include "ImageRenderer.h"

ImageRenderer::ImageRenderer(int width, int height) {
	fbo = new Fbo(width, height, 0);
}

void ImageRenderer::RenderQuad() {
	if (fbo != nullptr) {
		fbo->BindFrameBuffer();
	}

	glClear(GL_COLOR_BUFFER_BIT);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	if (fbo != nullptr) {
		fbo->UnbindFrameBuffer();
	}
}

GLuint ImageRenderer::GetOutputTexture() {
	return fbo->colourTexture;
}

void ImageRenderer::CleanUp() {
	if (fbo != nullptr) {
		fbo->CleanUp();
	}
}

ImageRenderer::ImageRenderer() = default;

ImageRenderer::~ImageRenderer() = default;
