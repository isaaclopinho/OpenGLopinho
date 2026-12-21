#include "FlareRenderer.h"
#include "Game.h"


void FlareRenderer::render(std::vector<FlareTexture> flares, float brightness)
{

	prepare(brightness);
	for (const auto & flare : flares) {
		renderFlare(flare);
	}
	endRendering();
}

void FlareRenderer::prepare(float brightness)
{
	shader->start();
	shader->loadBrightness(brightness);

	glBindVertexArray(quad.vaoID);
	glEnableVertexAttribArray(0);
	glEnable(GL_BLEND);
	glDepthMask(false);
	

}

void FlareRenderer::renderFlare(FlareTexture flare)
{
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, flare.texture);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);

	glm::vec2 scale = glm::vec2(flare.scale, flare.scale * Game::GetInstance()->GetAspectRatio());
	glm::vec2 centerPos = flare.screenPos;
	glm::vec4 transform = glm::vec4(centerPos.x, centerPos.y, scale.x, scale.y);
	shader->loadTransform(transform);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

}

void FlareRenderer::endRendering()
{
	glDepthMask(true);
	glDisable(GL_BLEND);
	glBindVertexArray(quad.vaoID);
	glDisableVertexAttribArray(0);
	shader->stop();
}

FlareRenderer::FlareRenderer()
{
	std::vector<glm::vec2> POSITIONS = {glm::vec2 (-0.5f, -0.5f), glm::vec2(-0.5f, 0.5f), glm::vec2(0.5f, -0.5f), glm::vec2(0.5f, 0.5f) };

	quad = Loader::loadToVAO(POSITIONS);
	shader = new FlareShader();
	
}


FlareRenderer::~FlareRenderer()
= default;
