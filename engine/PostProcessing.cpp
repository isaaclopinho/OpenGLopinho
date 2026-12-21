/*
 * PostProcessing.cpp
 */

#include "PostProcessing.h"

void PostProcessing::DoPostProcessing(GLuint colourTexture) {
	Start();
	cc.Render(colourTexture);
	End();
}

void PostProcessing::CleanUp() {
}

void PostProcessing::Start() {
	glBindVertexArray(quad.vaoID);
	glEnableVertexAttribArray(0);
	glDisable(GL_DEPTH_TEST);
}

void PostProcessing::End() {
	glEnable(GL_DEPTH_TEST);
	glDisableVertexAttribArray(0);
	glBindVertexArray(0);
}

void PostProcessing::Init() {
	std::vector<glm::vec2> positions = {glm::vec2(-1, 1), glm::vec2(-1, -1), glm::vec2(1, 1), glm::vec2(1, -1)};
	quad = Loader::LoadToVao(positions);
	cc = ContrastChanger();
}

PostProcessing::~PostProcessing() = default;
