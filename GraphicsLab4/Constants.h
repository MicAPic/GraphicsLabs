#pragma once

#include <glm/glm.hpp>

namespace Const {
	constexpr int WINDOW_WIDTH = 800;
	constexpr int WINDOW_HEIGHT = 600;
	constexpr const char* WINDOW_TITLE = "GraphicsLab4";

	constexpr float FOV = 45.0f;
	constexpr float ASPECT_RATIO = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
	constexpr float NEAR_PLANE = 0.1f;
	constexpr float FAR_PLANE = 100.0f;

	constexpr float MOUSE_START_X = WINDOW_WIDTH / 2.0f;
	constexpr float MOUSE_START_Y = WINDOW_HEIGHT / 2.0f;

	const glm::vec3 CLEAR_COLOR = glm::vec3(0.2f, 0.3f, 0.3f);
	const glm::vec3 CAMERA_START_POSITION = glm::vec3(0.0f, 0.0f, 3.0f);

	constexpr unsigned int SHADOW_WIDTH = 1024;
	constexpr unsigned int SHADOW_HEIGHT = 1024;

	const glm::vec3 LIGHT_DIRECTION = glm::vec3(-0.2f, -1.0f, -0.3f);
	constexpr float LIGHT_DISTANCE = 15.0f;
	constexpr float LIGHT_ORTHO_SIZE = 20.0f;
	constexpr float LIGHT_NEAR_PLANE = 1.0f;
	constexpr float LIGHT_FAR_PLANE = 40.0f;
}
