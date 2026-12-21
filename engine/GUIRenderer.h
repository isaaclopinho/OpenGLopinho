/*
 * GUIRenderer.h
 *
 * Draws textured quads in screen space (HUD, menus).
 */

#ifndef GUIRENDERER_H_
#define GUIRENDERER_H_

#include <glm/glm.hpp>

#include "GUIShader.h"
#include "GUITexture.h"
#include "Loader.h"
#include "RawModel.h"

class GUIRenderer {
public:
	GUIShader* shader;
	RawModel quad;
	RawModel line;
	GUIRenderer();
	void Render(const std::vector<GUITexture>& guis);
	~GUIRenderer();
};

#endif /* GUIRENDERER_H_ */
