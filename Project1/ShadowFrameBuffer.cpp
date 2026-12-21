#include "ShadowFrameBuffer.h"
#include "MasterRenderer.h"
#include "Game.h"
#include <glm/gtc/matrix_transform.hpp>

void ShadowFrameBuffer::init()
{
	glGenFramebuffers(1, &depthMapFBO);

	// 24-bit depth, compared in hardware (sampler2DShadow) with bilinear filtering: every
	// lookup is already a 2x2 PCF, which the shader widens to soft edges
	glGenTextures(1, &depthTexture);
	glBindTexture(GL_TEXTURE_2D, depthTexture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24,
		SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, nullptr);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
	// outside the map: depth 1 = lit
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	const float border[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, border);

	glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTexture, 0);
	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void ShadowFrameBuffer::bindFrameBuffer()
{
	glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
	glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
	glClear(GL_DEPTH_BUFFER_BIT);
}

void ShadowFrameBuffer::unbindFrameBuffer()
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, Game::GetInstance()->WIDTH, Game::GetInstance()->HEIGHT);
}

void ShadowFrameBuffer::bindShadowMap()
{
	glActiveTexture(GL_TEXTURE4);
	glBindTexture(GL_TEXTURE_2D, depthTexture);
}

void ShadowFrameBuffer::Update(glm::vec3 focus, glm::vec3 lightDirection, glm::vec3 viewForward)
{
	const glm::vec3 toLight = glm::normalize(lightDirection);
	const glm::vec3 up = std::abs(toLight.y) > 0.9f ? glm::vec3(0, 0, 1) : glm::vec3(0, 1, 0);
	// light view at the origin: only rotates, so the area can be snapped to texels below
	const glm::mat4 lightView = glm::lookAt(glm::vec3(0), -toLight, up);

	glm::vec3 ahead(viewForward.x, 0, viewForward.z);
	if (glm::length(ahead) > 1e-4f)
		ahead = glm::normalize(ahead);
	const glm::vec3 centre = focus + ahead * forwardOffset;

	// snap the centre to whole texels: the map then moves in texel steps and the shadows
	// don't shimmer while the player walks
	glm::vec3 c = glm::vec3(lightView * glm::vec4(centre, 1.0f));
	const float texel = 2.0f * halfSize / (float)SHADOW_WIDTH;
	c.x = std::floor(c.x / texel) * texel;
	c.y = std::floor(c.y / texel) * texel;

	// the view looks down -z: points in front have negative z
	const glm::mat4 lightProjection = glm::ortho(c.x - halfSize, c.x + halfSize, c.y - halfSize, c.y + halfSize,
		-c.z - depthHalfRange, -c.z + depthHalfRange);

	const glm::mat4 lightSpace = lightProjection * lightView;
	renderer->projectionViewMatrix = lightSpace;
	MasterRenderer::GetInstance().lightSpaceMatrix = lightSpace;
}

void ShadowFrameBuffer::renderSceneOnBuffer() {
	bindFrameBuffer();
	// constant + slope-scaled depth bias against shadow acne
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(1.5f, 4.0f);
	renderer->render(MasterRenderer::GetInstance().entities);
	glDisable(GL_POLYGON_OFFSET_FILL);
	unbindFrameBuffer();
}


ShadowFrameBuffer::ShadowFrameBuffer() : SHADOW_WIDTH(1024), SHADOW_HEIGHT(1024)
{
	renderer = new ShadowMapEntityRenderer(projectionViewMatrix());
	init();
}

ShadowFrameBuffer::ShadowFrameBuffer(unsigned int SHADOW_WIDTH, unsigned int SHADOW_HEIGHT): SHADOW_WIDTH(SHADOW_WIDTH), SHADOW_HEIGHT(SHADOW_HEIGHT)
{
	renderer = new ShadowMapEntityRenderer(projectionViewMatrix());
	init();
}


glm::mat4 ShadowFrameBuffer::projectionViewMatrix() {
	glm::mat4 lightProjection, lightView;
	glm::mat4 lightSpaceMatrix;
	glm::vec3 lightPos = glm::vec3(-2.0, 200.0, -1.0);
	float near_plane = 1.0f, far_plane = 600.5f*3.4f;
	lightProjection = glm::ortho(-1000.0f*2.5f, 1000.0f*3.4f, -100.0f*3.4f, 600.0f*3.4f, near_plane, far_plane);
	lightView = glm::lookAt(lightPos, glm::vec3(0.0f), glm::vec3(0.0, 1.0, 0.0));
	lightSpaceMatrix = lightProjection * lightView;
	MasterRenderer::GetInstance().lightSpaceMatrix = lightSpaceMatrix;
	return lightSpaceMatrix;
}


ShadowFrameBuffer::~ShadowFrameBuffer()
= default;
