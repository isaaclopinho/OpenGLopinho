/*
 * Maths.h
 *
 * Math helpers: transformation, view and projection matrices.
 */

#ifndef MATHS_H_
#define MATHS_H_

#include <assimp/scene.h>
#include <btBulletDynamicsCommon.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "Camera.h"

class Maths {
public:
	static glm::mat4 CreateTransformationMatrix(glm::vec3 translation, glm::vec3 rotation, glm::vec3 scale);
	static glm::mat4 CreateTransformationMatrix(glm::vec2 translation, glm::vec2 scale);
	static glm::mat4 CreateViewMatrix(Camera camera);
	static glm::mat4 Mat4FromAiMat4(aiMatrix4x4 mat);
	static aiMatrix4x4 AiMat4FromMat4(glm::mat4 mat);
	static glm::vec3 Vec3FromAiVec3(aiVector3D vec);
	static glm::quat QuatFromAiQuat(aiQuaternion q);
	static glm::mat4 CreateProjectionMatrix(float fov, float nearPlane, float farPlane);
	static btVector3 GlmToBullet(const glm::vec3& v);
	static glm::vec3 BulletToGlm(const btVector3& v);
	static glm::quat BulletToGlm(const btQuaternion& q);
	static btMatrix3x3 GlmToBullet(const glm::mat3& m);
	static btTransform GlmToBullet(const glm::mat4& m);
	static glm::mat4 BulletToGlm(const btTransform& t);
	static btQuaternion GlmToBullet(const glm::quat& q);
	Maths();
	~Maths();
};

#endif /* MATHS_H_ */
