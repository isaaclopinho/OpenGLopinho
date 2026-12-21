#include "PostProcessing.h"


void PostProcessing::doPostProcessing(GLuint colourTexture)
{
	start();
	cc.render(colourTexture);
	end();
}


void PostProcessing::cleanUp()
{
}


void PostProcessing::start()
{
	glBindVertexArray(quad.vaoID);
	glEnableVertexAttribArray(0);
	glDisable(GL_DEPTH_TEST);
}


void PostProcessing::end()
{
	glEnable(GL_DEPTH_TEST);
	glDisableVertexAttribArray(0);
	glBindVertexArray(0);
}


void PostProcessing::init()
{
	std::vector<glm::vec2> POSITIONS = { glm::vec2(-1, 1), glm::vec2(-1, -1), glm::vec2(1, 1), glm::vec2(1, -1) };
	quad = Loader::loadToVAO(POSITIONS);
	cc = ContrastChanger();
}


PostProcessing::~PostProcessing()
= default;
