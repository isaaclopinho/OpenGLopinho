#pragma once
#include "ShaderProgram.h"
#include "Camera.h"
#include "Light.h"
#include "Maths.h"
#include <vector>

#define NLIGHT 24

class AnimatedShader :
	public ShaderProgram
{
private:
	GLint location_transformationMatrix;
	GLint location_projectionMatrix;
	GLint location_viewMatrix;

	GLint location_usingShadow;

	GLint location_diffuseMap, location_specularMap, location_emissionMap, location_shineness;
	GLint location_normalMap;
	GLint location_viewPos;
	GLint location_shadowMap;
	GLint location_lightSpaceMatrix;
	GLint location_normalMatrix;
	GLint location_receiveShadows;
	GLint location_numPointLights;
	GLint location_pointLightRange[NLIGHT];

	GLint location_dirLightDirection;
	GLint location_dirLightAmbient;
	GLint location_dirLightDiffuse;
	GLint location_dirLightSpecular;

	GLint location_spotLightPosition;
	GLint location_spotLightDirection;
	GLint location_spotLightCutoff;
	GLint location_spotLightOuterCutoff;
	GLint location_spotLightConstant;
	GLint location_spotLightLinear;
	GLint location_spotLightQuadratic;
	GLint location_spotLightAmbient;
	GLint location_spotLightDiffuse;
	GLint location_spotLightSpecular;

	GLint location_pointLightPosition[NLIGHT];

	GLint location_pointLightConstant[NLIGHT];
	GLint location_pointLightLinear[NLIGHT];
	GLint location_pointLightQuadratic[NLIGHT];

	GLint location_pointLightAmbient[NLIGHT];
	GLint location_pointLightDiffuse[NLIGHT];
	GLint location_pointLightSpecular[NLIGHT];

	GLint location_it;
	int lgBones[100];
	int lAnimated;

public:
	void bindAttributes() override;
	void getAllUniformLocations() override;
	void connectMaps();
	void SetSpotLightProperties(glm::vec3 pos, glm::vec3 dir, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, int lightDistance, float cutOff, float outer);
	void SetDirectionalLightProperties(glm::vec3 dir, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular);
	void SetPointLightProperties(int i, glm::vec3 pos, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, int lightDistance);
	glm::vec3 lightConstants(int dist);
	void materialProperties(float shininess);
	void lightSpace(glm::mat4 light);
	void loadViewPos(glm::vec3 cameraPos);
	void loadTransformationMatrix(glm::mat4 matrix);
	void loadNormalMatrix(const glm::mat3& matrix);
	void loadReceiveShadows(bool receive);
	void SetPointLightCount(int count);
	void loadProjectionMatrix(glm::mat4 matrix);
	void loadViewMatrix(Camera camera);
	void usingShadow(int us);
	void loadit(float it);

	void LoadBoneMatrices(const std::vector<glm::mat4>& matrices);
	void LoadBoolAnimated(int value);
			
	AnimatedShader();
	~AnimatedShader();
};


//#pragma once
//#include "ShaderProgram.h"
//#include "Camera.h"
//#include "Light.h"
//#include "Maths.h"
//#include <glm/glm.hpp>
//#include <string>
//#include <vector>
//
//using namespace glm;
//
//class AnimatedShader : public ShaderProgram {
//	int lTransMatrix;
//	int lProjMatrix;
//	int lViewMatrix;
//	int lLightPosition;
//	int lLightColor;
//	int lShineDamper;
//	int lReflectivity;
//	int lgBones[100];
//	int lAnimated;
//	int m_WVPLocation;
//	int m_WorldMatrixLocation;
//	int m_lightPosLocation;
//	int lViewPos;
//
//public:
//	void LoadTransformationMatrix(glm::mat4 matrix);
//	void LoadProjectionMatrix(glm::mat4 matrix);
//	void LoadBoneMatrices(std::vector<glm::mat4> matrices);
//	void LoadViewMatrix(Camera cam);
//	void LoadLight(DirectionalLight light);
//	void LoadShineVars(float damper, float shine);
//	void LoadViewPos(vec3 pos);
//	void LoadBoolAnimated(int value);
//	AnimatedShader();
//protected:
//	void bindAttributes();
//	void getAllUniformLocations();
//};