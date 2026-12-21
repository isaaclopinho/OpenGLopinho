/*
 * AnimatedShader.cpp
 */

#include "AnimatedShader.h"

AnimatedShader::AnimatedShader()
	: ShaderProgram("shaders/animated.vs", "shaders/animated.fs") {
	BindAttributes();
	ShaderProgram::LinkAndValidateProgram();
	GetAllUniformLocations();
}

AnimatedShader::~AnimatedShader() = default;

void AnimatedShader::BindAttributes() {
	BindAttribute(0, "aPos");
	BindAttribute(1, "aTexCoords");
	BindAttribute(2, "aNormal");
	BindAttribute(3, "BoneIDs");
	BindAttribute(4, "pesos");
}

void AnimatedShader::GetAllUniformLocations() {
	locationIt = ShaderProgram::GetUniformLocation("it");

	locationTransformationMatrix = ShaderProgram::GetUniformLocation("model");
	locationProjectionMatrix = ShaderProgram::GetUniformLocation("projection");
	locationViewMatrix = ShaderProgram::GetUniformLocation("view");

	locationShininess = ShaderProgram::GetUniformLocation("material.shininess");
	locationEmissionMap = ShaderProgram::GetUniformLocation("material.emission");
	locationDiffuseMap = ShaderProgram::GetUniformLocation("material.diffuse");
	locationSpecularMap = ShaderProgram::GetUniformLocation("material.specular");

	locationNormalMap = ShaderProgram::GetUniformLocation("normalMap");
	locationShadowMap = ShaderProgram::GetUniformLocation("shadowMap");
	locationLightSpaceMatrix = ShaderProgram::GetUniformLocation("lightSpaceMatrix");
	locationNormalMatrix = ShaderProgram::GetUniformLocation("normalMatrix");
	locationReceiveShadows = ShaderProgram::GetUniformLocation("receiveShadows");
	locationTint = ShaderProgram::GetUniformLocation("tint");
	locationFog = ShaderProgram::GetUniformLocation("fog");
	locationNumPointLights = ShaderProgram::GetUniformLocation("numPointLights");

	locationViewPos = ShaderProgram::GetUniformLocation("viewPos");

	locationSpotLightPosition = ShaderProgram::GetUniformLocation("light.position");
	locationSpotLightDirection = ShaderProgram::GetUniformLocation("light.direction");

	locationSpotLightAmbient = ShaderProgram::GetUniformLocation("light.ambient");
	locationSpotLightDiffuse = ShaderProgram::GetUniformLocation("light.diffuse");
	locationSpotLightSpecular = ShaderProgram::GetUniformLocation("light.specular");

	locationSpotLightCutoff = ShaderProgram::GetUniformLocation("light.cutOff");
	locationSpotLightOuterCutoff = ShaderProgram::GetUniformLocation("light.outerCutOff");

	locationSpotLightConstant = ShaderProgram::GetUniformLocation("light.constant");
	locationSpotLightLinear = ShaderProgram::GetUniformLocation("light.linear");
	locationSpotLightQuadratic = ShaderProgram::GetUniformLocation("light.quadratic");

	locationUsingShadow = ShaderProgram::GetUniformLocation("usingShadow");

	locationDirLightDirection = ShaderProgram::GetUniformLocation("dirLight.direction");
	locationDirLightAmbient = ShaderProgram::GetUniformLocation("dirLight.ambient");
	locationDirLightDiffuse = ShaderProgram::GetUniformLocation("dirLight.diffuse");
	locationDirLightSpecular = ShaderProgram::GetUniformLocation("dirLight.specular");

	for (int i = 0; i < NLIGHT; i++) {
		locationPointLightPosition[i] = ShaderProgram::GetUniformLocation("pointLights[" + std::to_string(i) + "].position");

		locationPointLightConstant[i] = ShaderProgram::GetUniformLocation("pointLights[" + std::to_string(i) + "].constant");
		locationPointLightLinear[i] = ShaderProgram::GetUniformLocation("pointLights[" + std::to_string(i) + "].linear");
		locationPointLightQuadratic[i] = ShaderProgram::GetUniformLocation("pointLights[" + std::to_string(i) + "].quadratic");
		locationPointLightRange[i] = ShaderProgram::GetUniformLocation("pointLights[" + std::to_string(i) + "].range");

		locationPointLightAmbient[i] = ShaderProgram::GetUniformLocation("pointLights[" + std::to_string(i) + "].ambient");
		locationPointLightDiffuse[i] = ShaderProgram::GetUniformLocation("pointLights[" + std::to_string(i) + "].diffuse");
		locationPointLightSpecular[i] = ShaderProgram::GetUniformLocation("pointLights[" + std::to_string(i) + "].specular");
	}

	lAnimated = ShaderProgram::GetUniformLocation("animated");

	for (int i = 0; i < 100; i++) {
		std::ostringstream local;

		local << "gBones[" << i << "]";
		lgBones[i] = ShaderProgram::GetUniformLocation(local.str());
	}
}

void AnimatedShader::ConnectMaps() {
	ShaderProgram::LoadInt(locationDiffuseMap, 0);
	ShaderProgram::LoadInt(locationSpecularMap, 1);
	ShaderProgram::LoadInt(locationEmissionMap, 2);
	ShaderProgram::LoadInt(locationNormalMap, 3);
	ShaderProgram::LoadInt(locationShadowMap, 4);
}

void AnimatedShader::SetSpotLightProperties(glm::vec3 pos, glm::vec3 lightDirection, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, int lightDistance, float cutOff, float outerCutoff) {
	glm::vec3 k = LightConstants(lightDistance);

	ShaderProgram::LoadFloat(locationSpotLightConstant, k.x);
	ShaderProgram::LoadFloat(locationSpotLightLinear, k.y);
	ShaderProgram::LoadFloat(locationSpotLightQuadratic, k.z);
	ShaderProgram::LoadVector(locationSpotLightPosition, pos);
	ShaderProgram::LoadVector(locationSpotLightDirection, lightDirection);
	ShaderProgram::LoadFloat(locationSpotLightCutoff, cutOff);
	ShaderProgram::LoadFloat(locationSpotLightOuterCutoff, outerCutoff);
	ShaderProgram::LoadVector(locationSpotLightAmbient, ambient);
	ShaderProgram::LoadVector(locationSpotLightDiffuse, diffuse);
	ShaderProgram::LoadVector(locationSpotLightSpecular, specular);
}

void AnimatedShader::SetDirectionalLightProperties(glm::vec3 dir, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular) {
	ShaderProgram::LoadVector(locationDirLightDirection, dir);
	ShaderProgram::LoadVector(locationDirLightAmbient, ambient);
	ShaderProgram::LoadVector(locationDirLightDiffuse, diffuse);
	ShaderProgram::LoadVector(locationDirLightSpecular, specular);
}

void AnimatedShader::SetPointLightProperties(int i, glm::vec3 pos, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, int lightDistance) {
	glm::vec3 k = LightConstants(lightDistance);

	ShaderProgram::LoadFloat(locationPointLightConstant[i], k.x);
	ShaderProgram::LoadFloat(locationPointLightLinear[i], k.y);
	ShaderProgram::LoadFloat(locationPointLightQuadratic[i], k.z);
	// distance where the light's strongest channel falls under 1/256 (invisible):
	// solve quadratic*d^2 + linear*d + constant = 256 * brightest
	const float brightest = std::max({ambient.x, ambient.y, ambient.z, diffuse.x, diffuse.y, diffuse.z, specular.x, specular.y, specular.z});
	const float c = k.x - 256.0f * brightest;
	float range = 0.0f;
	if (brightest > 0.0f) {
		range = k.z > 0.0f ? (-k.y + std::sqrt(k.y * k.y - 4.0f * k.z * c)) / (2.0f * k.z) : (k.y > 0.0f ? -c / k.y : 1e9f);
	}
	ShaderProgram::LoadFloat(locationPointLightRange[i], range);
	ShaderProgram::LoadVector(locationPointLightPosition[i], pos);
	ShaderProgram::LoadVector(locationPointLightAmbient[i], ambient);
	ShaderProgram::LoadVector(locationPointLightDiffuse[i], diffuse);
	ShaderProgram::LoadVector(locationPointLightSpecular[i], specular);
}

glm::vec3 AnimatedShader::LightConstants(int dist) {
	glm::vec3 k = glm::vec3();

	switch (dist) {
	case 7:
		k = glm::vec3(1, 0.7, 1.8);
		break;
	case 13:
		k = glm::vec3(1, 0.35, 0.44);
		break;
	case 20:
		k = glm::vec3(1.0, 0.22, 0.20);
		break;
	case 32:
		k = glm::vec3(1.0, 0.14, 0.07);
		break;
	case 50:
		k = glm::vec3(1.0, 0.09, 0.032);
		break;
	case 65:
		k = glm::vec3(1.0, 0.07, 0.017);
		break;
	case 100:
		k = glm::vec3(1.0, 0.045, 0.0075);
		break;
	case 160:
		k = glm::vec3(1.0, 0.027, 0.0028);
		break;
	case 200:
		k = glm::vec3(1.0, 0.022, 0.0019);
		break;
	case 325:
		k = glm::vec3(1.0, 0.014, 0.0007);
		break;
	case 600:
		k = glm::vec3(1.0, 0.007, 0.0002);
		break;
	case 3250:
		k = glm::vec3(1.0, 0.0014, 0.000007);
		break;
	default:
		k = glm::vec3(1, 0.7, 1.8);
		break;
	}

	return k;
}

void AnimatedShader::MaterialProperties(float shininess) {
	ShaderProgram::LoadFloat(locationShininess, shininess);
}

void AnimatedShader::LightSpace(glm::mat4 light) {
	ShaderProgram::LoadMatrix(locationLightSpaceMatrix, light);
}

void AnimatedShader::LoadViewPos(glm::vec3 cameraPos) {
	ShaderProgram::LoadVector(locationViewPos, cameraPos);
}

void AnimatedShader::LoadTransformationMatrix(glm::mat4 matrix) {
	ShaderProgram::LoadMatrix(locationTransformationMatrix, matrix);
}

void AnimatedShader::LoadNormalMatrix(const glm::mat3& matrix) {
	glUniformMatrix3fv(locationNormalMatrix, 1, GL_FALSE, glm::value_ptr(matrix));
}

void AnimatedShader::LoadReceiveShadows(bool receive) {
	ShaderProgram::LoadInt(locationReceiveShadows, receive ? 1 : 0);
}

void AnimatedShader::LoadFog(const glm::vec4& fog) {
	glUniform4f(locationFog, fog.r, fog.g, fog.b, fog.a);
}

void AnimatedShader::LoadTint(const glm::vec4& tint) {
	glUniform4f(locationTint, tint.r, tint.g, tint.b, tint.a);
}

void AnimatedShader::SetPointLightCount(int count) {
	ShaderProgram::LoadInt(locationNumPointLights, count);
}

void AnimatedShader::LoadProjectionMatrix(glm::mat4 matrix) {
	ShaderProgram::LoadMatrix(locationProjectionMatrix, matrix);
}

void AnimatedShader::LoadViewMatrix(Camera camera) {
	glm::mat4 viewMatrix = Maths::CreateViewMatrix(camera);
	ShaderProgram::LoadMatrix(locationViewMatrix, viewMatrix);
}

void AnimatedShader::UsingShadow(int us) {
	ShaderProgram::LoadInt(locationUsingShadow, us);
}

void AnimatedShader::Loadit(float it) {
	ShaderProgram::LoadFloat(locationIt, it);
}

//
//

void AnimatedShader::LoadBoneMatrices(const std::vector<glm::mat4>& matrices) {
	LoadMatrixArray(lgBones, 100, matrices);
}

//
//
//
void AnimatedShader::LoadBoolAnimated(int value) {
	LoadInt(lAnimated, value);
}
//
//
//
//
//
//
//	for (int i = 0; i < 100; i++) {
//
