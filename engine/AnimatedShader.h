/*
 * AnimatedShader.h
 *
 * Shader of the skinned (animated) meshes: bone matrices, lights and shadow map.
 */

#ifndef ANIMATEDSHADER_H_
#define ANIMATEDSHADER_H_

#include <vector>

#include "Camera.h"
#include "Light.h"
#include "Maths.h"
#include "ShaderProgram.h"

constexpr int NLIGHT = 24; // size of the light arrays in the shaders

class AnimatedShader : public ShaderProgram {
private:
	GLint locationTransformationMatrix;
	GLint locationProjectionMatrix;
	GLint locationViewMatrix;

	GLint locationUsingShadow;

	GLint locationDiffuseMap, locationSpecularMap, locationEmissionMap, locationShininess;
	GLint locationNormalMap;
	GLint locationViewPos;
	GLint locationShadowMap;
	GLint locationLightSpaceMatrix;
	GLint locationNormalMatrix;
	GLint locationReceiveShadows;
	GLint locationTint;
	GLint locationFog;
	GLint locationNumPointLights;
	GLint locationPointLightRange[NLIGHT];

	GLint locationDirLightDirection;
	GLint locationDirLightAmbient;
	GLint locationDirLightDiffuse;
	GLint locationDirLightSpecular;

	GLint locationSpotLightPosition;
	GLint locationSpotLightDirection;
	GLint locationSpotLightCutoff;
	GLint locationSpotLightOuterCutoff;
	GLint locationSpotLightConstant;
	GLint locationSpotLightLinear;
	GLint locationSpotLightQuadratic;
	GLint locationSpotLightAmbient;
	GLint locationSpotLightDiffuse;
	GLint locationSpotLightSpecular;

	GLint locationPointLightPosition[NLIGHT];

	GLint locationPointLightConstant[NLIGHT];
	GLint locationPointLightLinear[NLIGHT];
	GLint locationPointLightQuadratic[NLIGHT];

	GLint locationPointLightAmbient[NLIGHT];
	GLint locationPointLightDiffuse[NLIGHT];
	GLint locationPointLightSpecular[NLIGHT];

	GLint locationIt;
	int lgBones[100];
	int lAnimated;

public:
	void BindAttributes() override;
	void GetAllUniformLocations() override;
	void ConnectMaps();
	void SetSpotLightProperties(glm::vec3 pos, glm::vec3 dir, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, int lightDistance, float cutOff, float outer);
	void SetDirectionalLightProperties(glm::vec3 dir, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular);
	void SetPointLightProperties(int i, glm::vec3 pos, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, int lightDistance);
	glm::vec3 LightConstants(int dist);
	void MaterialProperties(float shininess);
	void LightSpace(glm::mat4 light);
	void LoadViewPos(glm::vec3 cameraPos);
	void LoadTransformationMatrix(glm::mat4 matrix);
	void LoadNormalMatrix(const glm::mat3& matrix);
	void LoadReceiveShadows(bool receive);
	void LoadTint(const glm::vec4& tint);
	void LoadFog(const glm::vec4& fog);
	void SetPointLightCount(int count);
	void LoadProjectionMatrix(glm::mat4 matrix);
	void LoadViewMatrix(Camera camera);
	void UsingShadow(int us);
	void Loadit(float it);

	void LoadBoneMatrices(const std::vector<glm::mat4>& matrices);
	void LoadBoolAnimated(int value);

	AnimatedShader();
	~AnimatedShader();
};

//
//
// class AnimatedShader : public ShaderProgram {
//
// public:
// protected:

#endif /* ANIMATEDSHADER_H_ */
