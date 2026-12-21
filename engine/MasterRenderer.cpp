/*
 * MasterRenderer.cpp
 */

#include "MasterRenderer.h"

#include <algorithm>

void MasterRenderer::EnableCulling() {
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
}

void MasterRenderer::DisableCulling() {
	glDisable(GL_CULL_FACE);
}

void MasterRenderer::Render(SpotLight spotLight, std::vector<PointLight> pointLight, DirectionalLight directionalLight, Camera camera) {
	Prepare();

	animatedShader->Start();
	animatedShader->LoadViewPos(camera.position);
	animatedShader->LoadFog(fog);
	animatedShader->MaterialProperties(5);
	animatedShader->SetDirectionalLightProperties(directionalLight.direction, directionalLight.ambient, directionalLight.diffuse, directionalLight.specular);
	animatedShader->LightSpace(lightSpaceMatrix);

	if (usingShadow) {
		animatedShader->UsingShadow(1);
		animatedShader->Loadit(it);
	} else {
		animatedShader->UsingShadow(0);
	}

	// only the lights that emit anything, packed at the start (the shader loops over numPointLights)
	int activeLights = 0;
	for (size_t i = 0; i < pointLight.size() && activeLights < 24; i++) {
		const PointLight& l = pointLight[i];
		if (l.ambient == glm::vec3(0) && l.diffuse == glm::vec3(0) && l.specular == glm::vec3(0)) {
			continue;
		}
		animatedShader->SetPointLightProperties(activeLights++, l.position, l.ambient, l.diffuse, l.specular, l.distance);
	}
	animatedShader->SetPointLightCount(activeLights);

	animatedShader->SetSpotLightProperties(spotLight.position, spotLight.direction, spotLight.ambient, spotLight.diffuse, spotLight.specular, spotLight.distance, spotLight.cutOff, spotLight.outerCutOff);

	animatedShader->LoadViewMatrix(camera);

	// draw only what the camera can see (bounding sphere vs view frustum)
	visibleEntities.clear();
	const glm::mat4 viewProjection = camera.projectionMatrix * camera.viewMatrix;
	glm::vec4 planes[6];
	const glm::vec4 w(viewProjection[0][3], viewProjection[1][3], viewProjection[2][3], viewProjection[3][3]);
	for (int i = 0; i < 3; i++) {
		const glm::vec4 row(viewProjection[0][i], viewProjection[1][i], viewProjection[2][i], viewProjection[3][i]);
		planes[2 * i] = w + row;
		planes[2 * i + 1] = w - row;
	}
	for (Entity* e : entities) {
		const float maxScale = std::max(std::abs(e->scale.x), std::max(std::abs(e->scale.y), std::abs(e->scale.z)));
		const float radius = e->GetMesh()->boundingRadius * maxScale;
		bool inside = true;
		for (const glm::vec4& p : planes) {
			if (glm::dot(glm::vec3(p), e->position) + p.w < -radius * glm::length(glm::vec3(p))) {
				inside = false;
				break;
			}
		}
		if (inside) {
			visibleEntities.push_back(e);
		}
	}
	// same meshes one after the other: fewer vertex array / texture switches
	std::stable_sort(visibleEntities.begin(), visibleEntities.end(), [](Entity* a, Entity* b) { return a->GetMesh() < b->GetMesh(); });
	renderer->Render(visibleEntities);

	animatedShader->Stop();

	sbRenderer->Render(camera);

	pRenderer->Render(particles, camera);

	entities.clear();
}

void MasterRenderer::Prepare() {
	glEnable(GL_DEPTH_TEST);
	glClearColor(color.x, color.y, color.z, 1.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void MasterRenderer::ProcessEntity(Entity* go) {
	if (go->visible) {
		entities.emplace_back(go);
	}
}

void MasterRenderer::CleanUp() {
}

void MasterRenderer::CreateProjectionMatrix() {
	projectionMatrix = Maths::CreateProjectionMatrix(FOV, NEAR_PLANE, FAR_PLANE);
}

void MasterRenderer::ResetParticles() {
	particles.clear();
}

void MasterRenderer::UpdateAllParticles(float dt, Camera camera) {
	std::vector<std::pair<ParticleTexture, std::vector<Particle>>> deleteCandidates;

	for (auto&& it : particles) {
		for (int i = 0; i < it.second.size(); i++) {
			bool stillAlive = it.second[i].Update(dt, camera);

			if (!stillAlive) {
				it.second.erase(it.second.begin() + i);
			}
		}

		if (it.second.empty()) {
			deleteCandidates.emplace_back(it);
		}
	}

	for (auto i : deleteCandidates) {
		particles.erase(i.first);
	}
}

void MasterRenderer::AddParticle(Particle& particle) {
	particles[particle.texture].emplace_back(particle);
}

MasterRenderer::MasterRenderer()
	: color(glm::vec3(.1f, .1f, .1f)) {
	EnableCulling();
	animatedShader = new AnimatedShader();
	skyboxShader = new SkyboxShader();
	particleShader = new ParticleShader();

	CreateProjectionMatrix();

	renderer = new Renderer(animatedShader, projectionMatrix);
	sbRenderer = new SkyboxRenderer(skyboxShader, projectionMatrix);
	pRenderer = new ParticleRenderer(particleShader, projectionMatrix);
}

MasterRenderer::~MasterRenderer() = default;
