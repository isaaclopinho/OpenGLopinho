#pragma once
#include "Camera.h"
#include <unordered_map>
#include <vector>
#include "SkyboxShader.h"
#include "RawModel.h"
#include "Loader.h"


class SkyboxRenderer
{
	
public:
	RawModel cube;
	int texture, texture2;
	SkyboxShader * shader;
	float time = 0;
	float cd = 3600;
	SkyboxRenderer(SkyboxShader * shader, glm::mat4 proj);
	~SkyboxRenderer();
	void render(Camera camera);
	void bindTextures();
};

