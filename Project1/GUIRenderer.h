#pragma once
#include "RawModel.h"
#include "Loader.h"
#include "GUITexture.h"
#include <glm/glm.hpp>
#include "GUIShader.h"


class GUIRenderer
{
public:
	GUIShader * shader;
	RawModel quad;
	RawModel line;
	GUIRenderer();
	void render(const std::vector<GUITexture>& guis);
	~GUIRenderer();
};

