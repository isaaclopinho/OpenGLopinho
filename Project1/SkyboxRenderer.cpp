#include "SkyboxRenderer.h"
#include <glm/gtx/compatibility.hpp>
#include "Game.h"

SkyboxRenderer::SkyboxRenderer(SkyboxShader * shader, glm::mat4 projectionMatrix): shader(shader)
{
	float SIZE = 900;

	std::vector<std::string> TEXTURE_FILES = { "res/skybox/night/nightRight.png", "res/skybox/night/nightLeft.png", "res/skybox/night/nightTop.png", "res/skybox/night/nightBottom.png", "res/skybox/night/nightBack.png", "res/skybox/night/nightFront.png" };
	//vector<string> TEXTURE_FILES2 = TEXTURE_FILES;
	std::vector<std::string> TEXTURE_FILES2 = { "res/skybox/right.png", "res/skybox/left.png", "res/skybox/top.png", "res/skybox/bottom.png", "res/skybox/back.png", "res/skybox/front.png" };

	std::vector<glm::vec3> VERTICES = {
		glm::vec3(-SIZE,  SIZE, -SIZE),
		glm::vec3(-SIZE, -SIZE, -SIZE),
		glm::vec3(SIZE, -SIZE, -SIZE),
		glm::vec3(SIZE, -SIZE, -SIZE),
		glm::vec3(SIZE,  SIZE, -SIZE),
		glm::vec3(-SIZE,  SIZE, -SIZE),

		glm::vec3(-SIZE, -SIZE,  SIZE),
		glm::vec3(-SIZE, -SIZE, -SIZE),
		glm::vec3(-SIZE,  SIZE, -SIZE),
		glm::vec3(-SIZE,  SIZE, -SIZE),
		glm::vec3(-SIZE,  SIZE,  SIZE),
		glm::vec3(-SIZE, -SIZE,  SIZE),

		glm::vec3(SIZE, -SIZE, -SIZE),
		glm::vec3(SIZE, -SIZE,  SIZE),
		glm::vec3(SIZE,  SIZE,  SIZE),
		glm::vec3(SIZE,  SIZE,  SIZE),
		glm::vec3(SIZE,  SIZE, -SIZE),
		glm::vec3(SIZE, -SIZE, -SIZE),

		glm::vec3(-SIZE, -SIZE,  SIZE),
		glm::vec3(-SIZE,  SIZE,  SIZE),
		glm::vec3(SIZE,  SIZE,  SIZE),
		glm::vec3(SIZE,  SIZE,  SIZE),
		glm::vec3(SIZE, -SIZE,  SIZE),
		glm::vec3(-SIZE, -SIZE,  SIZE),

		glm::vec3(-SIZE,  SIZE, -SIZE),
		glm::vec3(SIZE,  SIZE, -SIZE),
		glm::vec3(SIZE,  SIZE,  SIZE),
		glm::vec3(SIZE,  SIZE,  SIZE),
		glm::vec3(-SIZE,  SIZE,  SIZE),
		glm::vec3(-SIZE,  SIZE, -SIZE),

		glm::vec3(-SIZE, -SIZE, -SIZE),
		glm::vec3(-SIZE, -SIZE,  SIZE),
		glm::vec3(SIZE, -SIZE, -SIZE),
		glm::vec3(SIZE, -SIZE, -SIZE),
		glm::vec3(-SIZE, -SIZE,  SIZE),
		glm::vec3(SIZE, -SIZE,  SIZE)
	};

	cube = Loader::loadToVAO(VERTICES);

	//cube.vaoID << " test " << cube.vertexCount);

	//SIZE);

	//SIZE);

	//SIZE);
	for(int i=0; i < 36; i++)
		//VERTICES[i])

	texture = Loader::LoadCubeMap(TEXTURE_FILES);
	texture2 = Loader::LoadCubeMap(TEXTURE_FILES2);
	//texture);
	

	shader->start();
	shader->connectTextureUnits();
	shader->loadProjectionMatrix(projectionMatrix);
	shader->stop();

}


SkyboxRenderer::~SkyboxRenderer()
= default;

void SkyboxRenderer::render(Camera camera) {
	shader->start();
	shader->loadViewMatrix(camera);
	glBindVertexArray(cube.vaoID);
	glEnableVertexAttribArray(0);
	bindTextures();



	time += Game::GetInstance()->GetDeltaTime();
	float t = time / cd;
	float smoothstep = t * t*t * (t * (6.0f*t - 15.0f) + 10.0f);

	shader->LoadBlend(glm::lerp(0.0f, 1.0f, smoothstep));
		
	if (time >= cd) {
		int temp = texture;
		texture = texture2;
		texture2 = temp;
		time = 0;
	}

	glDrawArrays(GL_TRIANGLES, 0, cube.vertexCount);
	glDisableVertexAttribArray(0);
	glBindVertexArray(0);
	shader->stop();
}

void SkyboxRenderer::bindTextures() {
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, texture);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_CUBE_MAP, texture2);

	
}
