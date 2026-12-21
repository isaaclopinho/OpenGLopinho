#pragma once
#include <GL/glew.h>
#include <iostream>


class Fbo
{
public:

	const int NONE = 0;
	const int DEPTH_TEXTURE = 1;
	const int DEPTH_RENDER_BUFFER = 2;

	bool multisample = false;
	int width = 0, height = 0;
	// 0 = not created (glDelete* ignores 0)
	GLuint frameBuffer = 0;

	GLuint colourTexture = 0;
	GLuint depthTexture = 0;
	GLuint depthBuffer = 0;
	GLuint colourBuffer = 0;

	GLuint depthShadowTexture = 0;

	Fbo(int width, int height);
	Fbo(int width, int height, int type);
	void cleanUp();
	void bindFrameBuffer();
	void unbindFrameBuffer();
	void bindToRead();
	void initialiseFrameBuffer(int type);
	void createFrameBuffer();
	void createTextureAttachment();

	void createDepthTextureAttachment();
	void resolveToFbo(Fbo & output);
	void resolveToScreen();
	void createMultisampleColourAttachment();
	void createDepthBufferAttachment();
	~Fbo();
};

