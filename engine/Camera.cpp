/*
 * Camera.cpp
 */

#include "Camera.h"

#include <glm/gtc/noise.hpp>

#include "InputManager.h"
#include "Maths.h"

float magnitude = 2;
float frequency = 10;
bool isShaking = false;

void Camera::CalculateCameraPosition(float hDistance, float vDistance) {
	float theta = targetRotation.y + angleAroundTarget;
	float offsetX = hDistance * sin(glm::radians(theta));
	float offsetZ = hDistance * cos(glm::radians(theta));
	position.x = targetPosition.x + offsetX;
	position.y = targetPosition.y - vDistance;
	position.z = targetPosition.z + offsetZ;
}

float Camera::CalculateHorizontalDistance() {
	return distanceFromTarget * glm::cos(glm::radians(pitch));
}

float Camera::CalculateVerticalDistance() {
	return distanceFromTarget * glm::sin(glm::radians(pitch));
}

void Camera::CalculateZoom(float z) {
	distanceFromTarget -= z;
}

void Camera::CalculatePitch(float p) {
	pitch -= p;
}

void Camera::CalculateAngleAroundPlayer(float a) {
	angleAroundTarget += a;
}

void Camera::Update(float delta, glm::vec3 pos, glm::vec3 rot) {
	targetPosition = pos;
	targetRotation = rot;

	if (InputManager::GetInstance().IsKeyDown(SDLK_F5)) {
		CalculateAngleAroundPlayer(-0.3f);
	}

	if (InputManager::GetInstance().IsKeyDown(SDLK_F6)) {
		CalculateAngleAroundPlayer(0.3f);
	}

	if (InputManager::GetInstance().IsKeyDown(SDLK_F7)) {
		CalculatePitch(0.1f);
	}

	if (InputManager::GetInstance().IsKeyDown(SDLK_F8)) {
		CalculatePitch(-0.1f);
	}

	if (InputManager::GetInstance().IsKeyDown(SDLK_F3)) {
		CalculateZoom(0.3f);
	}

	if (InputManager::GetInstance().IsKeyDown(SDLK_F4)) {
		CalculateZoom(-0.3f);
	}

	float horizontalDistance = CalculateHorizontalDistance();
	float verticalDistance = CalculateVerticalDistance();

	CalculateCameraPosition(horizontalDistance, verticalDistance + vDist);
	if (isShaking) {
		ApplyShake(PerlinShake(), position);
	}
	if (shakeTimeLeft > 0) {
		// centred noise (-1..1) that fades out over the shake
		shakeTimeLeft -= delta;
		const float t = SDL_GetTicks() / 1000.0f * 25.0f;
		const float fade = std::max(shakeTimeLeft, 0.0f) / shakeDuration;
		position += glm::vec3(glm::perlin(glm::vec2(t, 0.0f)), glm::perlin(glm::vec2(0.0f, t)), glm::perlin(glm::vec2(t, t))) * shakeStrength * fade;
	}
	yaw = -(targetRotation.y + angleAroundTarget);

	viewMatrix = Maths::CreateViewMatrix(*this);
}

void Camera::Move(glm::vec3 pos) {
	position += pos;
}

Camera::Camera()
	: position(glm::vec3(0)) {
	projectionMatrix = Maths::CreateProjectionMatrix(FOV, NEAR_PLANE, FAR_PLANE);
	viewMatrix = Maths::CreateViewMatrix(*this);
}

Camera::Camera(glm::vec3 position)
	: position(position) {
	projectionMatrix = Maths::CreateProjectionMatrix(FOV, NEAR_PLANE, FAR_PLANE);
	viewMatrix = Maths::CreateViewMatrix(*this);
}

Camera::~Camera() = default;

void Camera::ApplyShake(glm::vec2 noise, glm::vec3 pos) {
	glm::vec3 newPosition = position;
	newPosition.x = noise.x;
	newPosition.y = noise.y;
	newPosition.z = 0;
	position += newPosition;
}

void Camera::EnableShake() {
	isShaking = true;
}

void Camera::DisableShake() {
	isShaking = false;
}

glm::vec2 Camera::PerlinShake() {
	glm::vec2 result;
	float time = SDL_GetTicks() / 1000.0f;

	float seed = time * frequency;

	result.x = glm::clamp(glm::perlin(glm::vec2(seed, 0.0f)), 0.0f, 1.0f);
	result.y = glm::clamp(glm::perlin(glm::vec2(0.0f, seed)), 0.0f, 1.0f);
	result = result * magnitude;

	return result;
}

void Camera::Shake(float seconds, float strength) {
	shakeDuration = shakeTimeLeft = seconds;
	shakeStrength = strength;
}

// angle difference in degrees, wrapped to [-180, 180)
static float AngleDelta(float from, float to) {
	return std::fmod(std::fmod(to - from, 360.0f) + 540.0f, 360.0f) - 180.0f;
}

void Camera::UpdateThirdPerson(float dt, glm::vec3 target, float playerYaw, float moveAmount) {
	InputManager& input = InputManager::GetInstance();

	// manual orbit: mouse, arrow keys, right stick
	const float mouseSensitivity = 0.15f; // degrees per pixel
	const float keyOrbitSpeed = 120.0f, stickOrbitSpeed = 160.0f; // degrees per second
	float orbit = -input.GetMouseDeltaX() * mouseSensitivity;
	float tilt = input.GetMouseDeltaY() * mouseSensitivity * 0.5f;
	if (input.IsKeyDown(SDLK_LEFT)) {
		orbit += keyOrbitSpeed * dt;
	}
	if (input.IsKeyDown(SDLK_RIGHT)) {
		orbit -= keyOrbitSpeed * dt;
	}
	const float stickX = input.ControllerAxisValue(X360_RIGHTSTICK_X), stickY = input.ControllerAxisValue(X360_RIGHTSTICK_Y);
	if (std::abs(stickX) > 0.2f) {
		orbit -= stickX * stickOrbitSpeed * dt;
	}
	if (std::abs(stickY) > 0.2f) {
		tilt += stickY * stickOrbitSpeed * 0.5f * dt;
	}

	angleAroundTarget += orbit;
	pitch = glm::clamp(pitch + tilt, 2.0f, 40.0f);
	secondsSinceManualOrbit = (orbit != 0.0f) ? 0.0f : secondsSinceManualOrbit + dt;

	// swing back behind the player while they move and the camera is left alone
	if (secondsSinceManualOrbit > 1.0f && moveAmount > 0.1f) {
		const float behind = playerYaw - 180.0f;
		angleAroundTarget += AngleDelta(angleAroundTarget, behind) * (1.0f - std::exp(-1.8f * moveAmount * dt));
	}
	angleAroundTarget = std::fmod(angleAroundTarget, 360.0f);

	// follow the target smoothly (snappy horizontally, softer vertically, so jumps don't jolt)
	if (!hasSmoothTarget) {
		smoothTarget = target;
		hasSmoothTarget = true;
	}
	const float kH = 1.0f - std::exp(-14.0f * dt), kV = 1.0f - std::exp(-6.0f * dt);
	smoothTarget.x += (target.x - smoothTarget.x) * kH;
	smoothTarget.z += (target.z - smoothTarget.z) * kH;
	smoothTarget.y += (target.y - smoothTarget.y) * kV;

	Update(dt, smoothTarget, glm::vec3(0));
}

glm::vec3 Camera::GroundForward() const {
	// the camera sits at target + (sin, cos)(angle) * distance, looking back at the target
	return -glm::vec3(std::sin(glm::radians(angleAroundTarget)), 0.0f, std::cos(glm::radians(angleAroundTarget)));
}
