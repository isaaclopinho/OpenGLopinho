/*
 * SkyboxRenderer.cpp
 */

#include "SkyboxRenderer.h"

#include <glm/gtx/compatibility.hpp>

#include "Game.h"

SkyboxRenderer::SkyboxRenderer(SkyboxShader* shader, glm::mat4 projectionMatrix)
	: shader(shader) {
	float size = 900;

	std::vector<std::string> nightTextureFiles = {"img/skybox/night/right.png", "img/skybox/night/left.png", "img/skybox/night/top.png", "img/skybox/night/bottom.png", "img/skybox/night/back.png", "img/skybox/night/front.png"};
	std::vector<std::string> dayTextureFiles = {"img/skybox/day/right.png", "img/skybox/day/left.png", "img/skybox/day/top.png", "img/skybox/day/bottom.png", "img/skybox/day/back.png", "img/skybox/day/front.png"};

	std::vector<glm::vec3> vertices = {
		glm::vec3(-size, size, -size),
		glm::vec3(-size, -size, -size),
		glm::vec3(size, -size, -size),
		glm::vec3(size, -size, -size),
		glm::vec3(size, size, -size),
		glm::vec3(-size, size, -size),

		glm::vec3(-size, -size, size),
		glm::vec3(-size, -size, -size),
		glm::vec3(-size, size, -size),
		glm::vec3(-size, size, -size),
		glm::vec3(-size, size, size),
		glm::vec3(-size, -size, size),

		glm::vec3(size, -size, -size),
		glm::vec3(size, -size, size),
		glm::vec3(size, size, size),
		glm::vec3(size, size, size),
		glm::vec3(size, size, -size),
		glm::vec3(size, -size, -size),

		glm::vec3(-size, -size, size),
		glm::vec3(-size, size, size),
		glm::vec3(size, size, size),
		glm::vec3(size, size, size),
		glm::vec3(size, -size, size),
		glm::vec3(-size, -size, size),

		glm::vec3(-size, size, -size),
		glm::vec3(size, size, -size),
		glm::vec3(size, size, size),
		glm::vec3(size, size, size),
		glm::vec3(-size, size, size),
		glm::vec3(-size, size, -size),

		glm::vec3(-size, -size, -size),
		glm::vec3(-size, -size, size),
		glm::vec3(size, -size, -size),
		glm::vec3(size, -size, -size),
		glm::vec3(-size, -size, size),
		glm::vec3(size, -size, size)};

	cube = Loader::LoadToVao(vertices);

	texture = Loader::LoadCubeMap(nightTextureFiles);
	nextTexture = Loader::LoadCubeMap(dayTextureFiles);

	shader->Start();
	shader->ConnectTextureUnits();
	shader->LoadProjectionMatrix(projectionMatrix);
	shader->Stop();
}

SkyboxRenderer::~SkyboxRenderer() = default;

void SkyboxRenderer::Render(Camera camera) {
	shader->Start();
	shader->LoadViewMatrix(camera);
	glBindVertexArray(cube.vaoID);
	glEnableVertexAttribArray(0);
	BindTextures();
	GLint depthFunc;
	glGetIntegerv(GL_DEPTH_FUNC, &depthFunc);
	glDepthFunc(GL_LEQUAL); // depth 1.0 (the far plane) must pass
	glDepthMask(GL_FALSE);

	if (fixedSky) {
		shader->LoadBlend(0);
		glDrawArrays(GL_TRIANGLES, 0, cube.vertexCount);
		glDepthMask(GL_TRUE);
		glDepthFunc(depthFunc);
		glDisableVertexAttribArray(0);
		glBindVertexArray(0);
		shader->Stop();
		return;
	}

	time += Game::GetInstance()->GetDeltaTime();
	float t = time / dayCycleLength;
	float smoothstep = t * t * t * (t * (6.0f * t - 15.0f) + 10.0f);

	shader->LoadBlend(glm::lerp(0.0f, 1.0f, smoothstep));

	if (time >= dayCycleLength) {
		int temp = texture;
		texture = nextTexture;
		nextTexture = temp;
		time = 0;
	}

	glDrawArrays(GL_TRIANGLES, 0, cube.vertexCount);
	glDepthMask(GL_TRUE);
	glDepthFunc(depthFunc);
	glDisableVertexAttribArray(0);
	glBindVertexArray(0);
	shader->Stop();
}

void SkyboxRenderer::SetSky(const std::vector<std::string>& faces) {
	texture = nextTexture = Loader::LoadCubeMap(faces);
	fixedSky = true;
}

void SkyboxRenderer::SetDayNightCycle() {
	fixedSky = false;
	time = 0;
}

void SkyboxRenderer::BindTextures() {
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, texture);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_CUBE_MAP, nextTexture);
}
