#pragma once
#include "Entity.h"
#include "Camera.h"
#include "TerrainRenderer.h"
#include "Light.h"
#include <unordered_map>
#include <vector>
#include "Renderer.h"
#include "SkyboxRenderer.h"
#include "ParticleShader.h"
#include "ParticleRenderer.h"
#include "Pool.h"



class MasterRenderer
{	
public:
	float FOV = 70;
	float NEAR_PLANE = 0.1f;
	float FAR_PLANE = 1000;

	glm::vec3 color;
	glm::mat4 lightSpaceMatrix;
	glm::mat4 projectionMatrix;
	void createProjectionMatrix();
	std::vector<Entity*> entities;

	float it = 1.0f;

	bool usingShadow;
	std::vector<Entity*> visibleEntities; // entities that passed the frustum test this frame

	std::unordered_map<ParticleTexture, std::vector<Particle>> particless;

	Renderer *renderer;	
	SkyboxRenderer *sbRenderer;
	AnimatedShader *animatedShader;
	ParticleShader *particleShader;
	SkyboxShader *skyboxShader;
	ParticleRenderer *pRenderer;

	static void enableCulling();
	static void disableCulling();
	void render(SpotLight sun, std::vector<PointLight> point, DirectionalLight dl, Camera camera);
	
	void processEntity(Entity* go);
	
	void cleanUp();

	void prepare();

	static MasterRenderer& GetInstance() {
		static MasterRenderer masterRenderer;
		return masterRenderer;
	}

	void resetParticles();

	void updateAllParticles(float dt, Camera camera);
	
	void AddParticle(Particle & particle);

	MasterRenderer();
	~MasterRenderer();
};

