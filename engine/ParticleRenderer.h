/*
 * ParticleRenderer.h
 *
 * Draws the particles with instancing, sorted by texture.
 */

#ifndef PARTICLERENDERER_H_
#define PARTICLERENDERER_H_

#include <unordered_map>
#include <vector>

#include "Particle.h"
#include "ParticleShader.h"
#include "ParticleTexture.h"
#include "RawModel.h"

class ParticleRenderer {
public:
	static constexpr int MAX_INSTANCES = 10000;
	static constexpr int INSTANCE_DATA_LENGTH = 21;
	int pointer = 0;
	RawModel quad;
	ParticleShader* shader;

	int vbo;

	ParticleRenderer(ParticleShader* shader, glm::mat4 proj);
	~ParticleRenderer();
	void UpdateModelViewMatrix(glm::vec3 pos, float rotation, float scale, glm::mat4 view, std::vector<float>& f);
	void StoreMatrixData(glm::mat4 matrix, std::vector<float>& f);
	void StoreTexCoords(Particle particle, std::vector<float>& f);
	void Render(std::unordered_map<ParticleTexture, std::vector<Particle>> particles, Camera camera);
	void CleanUp();
	void Prepare();
	void FinishRendering();
};

#endif /* PARTICLERENDERER_H_ */
