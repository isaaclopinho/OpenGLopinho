#include "MasterRenderer.h"
#include "Debug.h"
#include <algorithm>

void MasterRenderer::enableCulling()
{

	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
}

void MasterRenderer::disableCulling()
{
	glDisable(GL_CULL_FACE);
}

void MasterRenderer::render(SpotLight spotLight, std::vector<PointLight> pointLight, DirectionalLight directionalLight, Camera camera)
{
	
	prepare();

	animatedShader->start();
	animatedShader->loadViewPos(camera.position);
	animatedShader->materialProperties(5);
	animatedShader->SetDirectionalLightProperties(directionalLight.direction, directionalLight.ambient, directionalLight.diffuse, directionalLight.specular);
	animatedShader->lightSpace(lightSpaceMatrix);
	
	if (usingShadow) {
		animatedShader->usingShadow(1);
		animatedShader->loadit(it);
	}
	else {
		animatedShader->usingShadow(0);
	}

	// only the lights that emit anything, packed at the start (the shader loops over numPointLights)
	int activeLights = 0;
	for (size_t i = 0; i < pointLight.size() && activeLights < 24; i++) {
		const PointLight& l = pointLight[i];
		if (l.ambient == glm::vec3(0) && l.diffuse == glm::vec3(0) && l.specular == glm::vec3(0))
			continue;
		animatedShader->SetPointLightProperties(activeLights++, l.position, l.ambient, l.diffuse, l.specular, l.distance);
	}
	animatedShader->SetPointLightCount(activeLights);

	animatedShader->SetSpotLightProperties(spotLight.position, spotLight.direction, spotLight.ambient, spotLight.diffuse, spotLight.specular, spotLight.distance, spotLight.cutOff, spotLight.outerCutOff);

	animatedShader->loadViewMatrix(camera);
	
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
		if (inside)
			visibleEntities.push_back(e);
	}
	// same meshes one after the other: fewer vertex array / texture switches
	std::stable_sort(visibleEntities.begin(), visibleEntities.end(), [](Entity* a, Entity* b) { return a->GetMesh() < b->GetMesh(); });
	renderer->render(visibleEntities);

	animatedShader->stop();

	sbRenderer->render(camera);
	
	pRenderer->render(particless, camera);

	entities.clear();
}


void MasterRenderer::prepare()
{
	glEnable(GL_DEPTH_TEST);
	glClearColor(color.x, color.y, color.z, 1.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void MasterRenderer::processEntity(Entity * go)
{
	entities.emplace_back(go);
}


void MasterRenderer::cleanUp()
{
}

void  MasterRenderer::createProjectionMatrix()
{
	projectionMatrix = Maths::createProjectionMatrix(FOV, NEAR_PLANE, FAR_PLANE);
}


void MasterRenderer::resetParticles() {
	
	particless.clear();


}

void MasterRenderer::updateAllParticles(float dt, Camera camera)
{

	std::vector<std::pair<ParticleTexture, std::vector<Particle>>> deleteCandidates;

	for (auto&& it : particless) {

		for (int i = 0; i < it.second.size(); i++) {
			bool stillAlive = it.second[i].Update(dt, camera);
			
			if (!stillAlive) {
				it.second.erase(it.second.begin() + i);
			}

		}

		/*sort(it.second.begin(), it.second.end(), [](const Particle& lhs, const Particle& rhs)
		{
			return lhs.distance > rhs.distance;
		});*/

		if (it.second.empty()) {
			deleteCandidates.emplace_back(it);
		}
	}


	for (auto i : deleteCandidates) {

		particless.erase(i.first);
	}
	
}

void MasterRenderer::AddParticle(Particle & particle)
{
	particless[particle.texture].emplace_back(particle);
	
}



MasterRenderer::MasterRenderer() : color(glm::vec3(.1f,.1f,.1f))
{
	enableCulling();
	animatedShader = new AnimatedShader();
	skyboxShader = new SkyboxShader();
	particleShader = new ParticleShader();

	createProjectionMatrix();

	renderer = new Renderer(animatedShader, projectionMatrix);	
	sbRenderer = new SkyboxRenderer(skyboxShader, projectionMatrix);
	pRenderer = new ParticleRenderer(particleShader, projectionMatrix);
}


MasterRenderer::~MasterRenderer()
= default;
