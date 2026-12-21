#pragma once
#include "ParticleShader.h"
#include "RawModel.h"
#include "Particle.h"
#include <vector>
#include "ParticleTexture.h"
#include <unordered_map>

class ParticleRenderer
{
public:
	const int MAX_INSTANCES = 10000;
	const int INSTANCE_DATA_LENGTH = 21;
	int pointer = 0;
	RawModel quad;
	ParticleShader * shader;

	int vbo;

	ParticleRenderer(ParticleShader * shader, glm::mat4 proj);
	~ParticleRenderer();
	void updateModelViewMatrix(glm::vec3 pos, float rotation, float scale, glm::mat4 view, std::vector<float> &f);
	void storeMatrixData(glm::mat4 matrix, std::vector<float> &f);
	void storeTexCoords(Particle particle, std::vector<float> &f);
	void render(std::unordered_map<ParticleTexture, std::vector<Particle>> particles, Camera camera);
	void cleanUp();
	void prepare();
	void finishRendering();
};

