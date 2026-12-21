/*
 * Camera.h
 *
 * Third-person camera that orbits and follows a target.
 */

#ifndef CAMERA_H_
#define CAMERA_H_

#include <iostream>

#include <glm/glm.hpp>

class Camera {
private:
	static constexpr float FOV = 70;
	static constexpr float NEAR_PLANE = 0.1f;
	static constexpr float FAR_PLANE = 1000;

public:
	glm::mat4 viewMatrix;
	glm::mat4 projectionMatrix;

	float distanceFromTarget = 10;
	float angleAroundTarget = 0;
	glm::vec3 position = glm::vec3();
	float pitch = 0;
	float yaw = 0;
	float roll;

	glm::vec3 targetPosition;
	glm::vec3 targetRotation;

	float vDist = 0;

	void CalculateCameraPosition(float hDistance, float vDistance);
	float CalculateHorizontalDistance();
	float CalculateVerticalDistance();
	void CalculateZoom(float z);
	void CalculatePitch(float p);
	void CalculateAngleAroundPlayer(float a);
	void Update(float delta, glm::vec3 pos, glm::vec3 rot);
	void Move(glm::vec3 pos);
	Camera();
	Camera(glm::vec3 position);
	~Camera();

	void ApplyShake(glm::vec2 noise, glm::vec3 pos);
	void EnableShake();
	void DisableShake();
	glm::vec2 PerlinShake();
	// Short shake that fades out (e.g. when an attack connects)
	void Shake(float seconds, float strength = 0.6f);

	// Third-person orbit camera: mouse / arrow keys / right stick turn it; when the
	// player moves without touching the camera it swings back behind them.
	// playerYaw: the player's facing (degrees); moveAmount: 0 (still) .. 1 (full speed)
	void UpdateThirdPerson(float dt, glm::vec3 target, float playerYaw, float moveAmount);
	// Direction the camera looks at, on the ground plane (for camera-relative movement)
	glm::vec3 GroundForward() const;

private:
	glm::vec3 smoothTarget = glm::vec3(0);
	bool hasSmoothTarget = false;
	float secondsSinceManualOrbit = 100;
	float shakeTimeLeft = 0, shakeDuration = 0, shakeStrength = 0;
};

#endif /* CAMERA_H_ */
