#pragma once
#include <glm/glm.hpp>
#include "Maths.h"
#include "Camera.h"
#include "GameSrc/Player.h"

class GameCamera : public Camera {

public:

	GameCamera(glm::vec3 pos) { position = pos; yaw = 180; pitch = 0; roll = 0; cameraFollowOffset = glm::vec3(0, 0.4, -1); smoothSpeed = 0.125f; };
	void Update();
	
private:
	void CameraFollow();
	void CheckOffset();

	Player* player = Player::getInstance();

	glm::vec3 cameraFollowOffset;
	btScalar smoothSpeed;
};
