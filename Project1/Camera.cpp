#include "Camera.h"
#include "InputManager.h"
#include "Maths.h"
#include <glm/gtc/noise.hpp>

float magnitude = 2;
float frequency = 10;
bool isShaking = false;

void Camera::calculateCameraPosition(float hDistance, float vDistance) {
	float theta = targetRotation.y + angleAroundTarget;
	float offsetX = hDistance * sin(glm::radians(theta));
	float offsetZ = hDistance * cos(glm::radians(theta));
	position.x = targetPosition.x + offsetX;
	position.y = targetPosition.y - vDistance;
	position.z = targetPosition.z + offsetZ;
}

float Camera::calculateHorizontalDistance() {
	return distanceFromTarget * glm::cos(glm::radians(pitch));
}

float Camera::calculateVerticalDistance() {
	return distanceFromTarget * glm::sin(glm::radians(pitch));
}



void Camera::calculateZoom(float z) {
	distanceFromTarget -= z;
	std::cout << "distance: "<<distanceFromTarget << std::endl;
}

void Camera::calculatePitch(float p) {
	pitch -= p;
	std::cout <<"pitch: "<< pitch << std::endl;
}

void Camera::calculateAngleAroundPlayer(float a) {
	angleAroundTarget += a;

	std::cout << "angle: " << angleAroundTarget << std::endl;
}


void Camera::Update(float delta,glm::vec3 pos, glm::vec3 rot) {

    targetPosition = pos;
    targetRotation = rot;

    if (InputManager::GetInstance().IsKeyDown(SDLK_F5)) {
        calculateAngleAroundPlayer(-0.3f);
    }

    if (InputManager::GetInstance().IsKeyDown(SDLK_F6)) {
        calculateAngleAroundPlayer(0.3f);
    }

    if (InputManager::GetInstance().IsKeyDown(SDLK_F7)) {
        calculatePitch(0.1f);
    }

    if (InputManager::GetInstance().IsKeyDown(SDLK_F8)) {
        calculatePitch(-0.1f);
    }

    if (InputManager::GetInstance().IsKeyDown(SDLK_F3)) {
        calculateZoom(0.3f);
    }

    if (InputManager::GetInstance().IsKeyDown(SDLK_F4)) {
        calculateZoom(-0.3f);
    }

    float horizontalDistance = calculateHorizontalDistance();
    float verticalDistance = calculateVerticalDistance();

    calculateCameraPosition(horizontalDistance, verticalDistance + vDist);
    if (isShaking) {
        ApplyShake (PerlinShake (), position);
        //        cout<<"shake"<<endl;
    }
    std::cout << "new pos: " << position.x << " " << position.y << std::endl;
    yaw = - (targetRotation.y + angleAroundTarget);

    viewMatrix = Maths::createViewMatrix(*this);
}

void Camera::move(glm::vec3 pos) { 
	position += pos; 
}

Camera::Camera() : position(glm::vec3(0)) {
	projectionMatrix = Maths::createProjectionMatrix(FOV, NEAR_PLANE, FAR_PLANE);
	viewMatrix = Maths::createViewMatrix(*this);
}

Camera::Camera(glm::vec3 position) : position(position) {
	projectionMatrix = Maths::createProjectionMatrix(FOV, NEAR_PLANE, FAR_PLANE);
	viewMatrix = Maths::createViewMatrix(*this);
}

Camera::~Camera() = default;

void Camera::ApplyShake(glm::vec2 noise, glm::vec3 pos){
    glm::vec3 newPosition = position;
    newPosition.x = noise.x;
    newPosition.y = noise.y;
    newPosition.z = 0;
    std::cout << "old pos: " << position.x << " " << position.y << std::endl;
    position += newPosition;
}

void Camera::EnableShake(){
    isShaking = true;
}

void Camera::DisableShake(){
    isShaking = false;
}

glm::vec2 Camera::PerlinShake(){
    glm::vec2 result;
    float time = SDL_GetTicks() / 1000.0f;
//    cout << "time: " << time << endl;
    
    float seed = time * frequency;
    
    std::cout << "perlin: " << glm::clamp(glm::perlin(glm::vec2(seed, 0.0f)), 0.0f, 1.0f) << std::endl;
    
    result.x = glm::clamp(glm::perlin(glm::vec2(seed, 0.0f)), 0.0f, 1.0f);
    result.y = glm::clamp(glm::perlin(glm::vec2(0.0f, seed)), 0.0f, 1.0f);
    std::cout << "result: " << result.x << " " << result.y << std::endl;
    result = result * magnitude;
    
    return result;
}

