/*
 * ContrastChanger.cpp
 */

#include "ContrastChanger.h"

#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif

void ContrastChanger::Render(GLuint texture) {
	shader->Start();
	shader->LoadOffset(SDL_GetTicks() / 1000.0 * 2 * 3.14159 * .75);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture);
	renderer->RenderQuad();
	shader->Stop();
}

void ContrastChanger::CleanUp() {
	renderer->CleanUp();
}

ContrastChanger::ContrastChanger() {
	shader = new ContrastShader();
	renderer = new ImageRenderer();
}

ContrastChanger::~ContrastChanger() = default;
