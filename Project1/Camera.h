#pragma once
#include <glm/glm.hpp>
#include <iostream>



class Camera
{
private:

	const float FOV = 70;
	const float NEAR_PLANE = 0.1f;
	const float FAR_PLANE = 1000;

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

	void calculateCameraPosition(float hDistance, float vDistance);
	float calculateHorizontalDistance();
	float calculateVerticalDistance();
	void calculateZoom(float z);
	void calculatePitch(float p);
	void calculateAngleAroundPlayer(float a);
	void Update(float delta, glm::vec3 pos, glm::vec3 rot); 	
	void move(glm::vec3 pos);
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

