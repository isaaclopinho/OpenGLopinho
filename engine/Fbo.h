/*
 * Fbo.h
 *
 * OpenGL framebuffer object (multisampled scene, resolve target, post-processing).
 */

#ifndef FBO_H_
#define FBO_H_

#include <iostream>

#include <GL/glew.h>

class Fbo {
public:
	static constexpr int NONE = 0;
	static constexpr int DEPTH_TEXTURE = 1;
	static constexpr int DEPTH_RENDER_BUFFER = 2;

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
	void CleanUp();
	void BindFrameBuffer();
	void UnbindFrameBuffer();
	void BindToRead();
	void InitialiseFrameBuffer(int type);
	void CreateFrameBuffer();
	void CreateTextureAttachment();

	void CreateDepthTextureAttachment();
	void ResolveToFbo(Fbo& output);
	void ResolveToScreen();
	void CreateMultisampleColourAttachment();
	void CreateDepthBufferAttachment();
	~Fbo();
};

#endif /* FBO_H_ */
