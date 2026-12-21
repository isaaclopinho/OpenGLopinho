/*
 * ShadowFrameBuffer.h
 *
 * Shadow map of the directional light, centered on the player.
 */

#ifndef SHADOWFRAMEBUFFER_H_
#define SHADOWFRAMEBUFFER_H_

#include <GL/glew.h>
#include <glm/glm.hpp>

#include "ShadowMapEntityRenderer.h"

// Directional-light shadow map that covers an area around a focus point (the player),
// instead of the whole level: much higher shadow resolution for a fraction of the cost.
class ShadowFrameBuffer {
public:
	unsigned int shadowWidth, shadowHeight;
	GLuint depthMapFBO = 0;
	GLuint depthTexture = 0;
	ShadowMapEntityRenderer* renderer;

	// Area the shadow map covers: a square of 2*halfSize world units (in light space),
	// centred forwardOffset units ahead of the focus along the view direction
	float halfSize = 170.0f;
	float forwardOffset = 110.0f;
	float depthHalfRange = 450.0f; // light-space depth around the centre that can cast shadows

public:
	void Init();
	void BindFrameBuffer();
	void UnbindFrameBuffer();
	void BindShadowMap();

	// Re-aims the shadow area every frame. lightDirection points towards the light (as the
	// directional light's direction in the shaders); viewForward is the camera's ground direction.
	void Update(glm::vec3 focus, glm::vec3 lightDirection, glm::vec3 viewForward);
	void RenderSceneOnBuffer();

	ShadowFrameBuffer();
	ShadowFrameBuffer(unsigned int shadowWidth, unsigned int shadowHeight);
	glm::mat4 ProjectionViewMatrix(); // fixed whole-level matrix, used until Update is called
	~ShadowFrameBuffer();
};

#endif /* SHADOWFRAMEBUFFER_H_ */
