/*
 * MasterRenderer.h
 *
 * Collects the entities of a frame and draws the scene: shadows, models, skybox
 * and particles.
 */

#ifndef MASTERRENDERER_H_
#define MASTERRENDERER_H_

#include <unordered_map>
#include <vector>

#include "Camera.h"
#include "Entity.h"
#include "Light.h"
#include "ParticleRenderer.h"
#include "ParticleShader.h"
#include "Renderer.h"
#include "SkyboxRenderer.h"

class MasterRenderer {
public:
	static constexpr float FOV = 70;
	static constexpr float NEAR_PLANE = 0.1f;
	static constexpr float FAR_PLANE = 1000;

	glm::vec3 color;
	glm::mat4 lightSpaceMatrix;
	glm::mat4 projectionMatrix;
	void CreateProjectionMatrix();
	std::vector<Entity*> entities;

	float it = 1.0f;
	// Distance fog of the lit models: rgb = colour (match the sky's horizon), a = density
	glm::vec4 fog = glm::vec4(0);

	bool usingShadow;
	std::vector<Entity*> visibleEntities; // entities that passed the frustum test this frame

	std::unordered_map<ParticleTexture, std::vector<Particle>> particles;

	Renderer* renderer;
	SkyboxRenderer* sbRenderer;
	AnimatedShader* animatedShader;
	ParticleShader* particleShader;
	SkyboxShader* skyboxShader;
	ParticleRenderer* pRenderer;

	static void EnableCulling();
	static void DisableCulling();
	void Render(SpotLight sun, std::vector<PointLight> point, DirectionalLight dl, Camera camera);

	void ProcessEntity(Entity* go);

	void CleanUp();

	void Prepare();

	static MasterRenderer& GetInstance() {
		static MasterRenderer masterRenderer;
		return masterRenderer;
	}

	void ResetParticles();

	void UpdateAllParticles(float dt, Camera camera);

	void AddParticle(Particle& particle);

	MasterRenderer();
	~MasterRenderer();
};

#endif /* MASTERRENDERER_H_ */
