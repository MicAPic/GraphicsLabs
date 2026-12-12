#pragma once

#include <glm/glm.hpp>

namespace Const {
	constexpr int WINDOW_WIDTH = 800;
	constexpr int WINDOW_HEIGHT = 600;
	constexpr const char* WINDOW_TITLE = "GraphicsLab3";

	constexpr float FOV = 45.0f;
	constexpr float ASPECT_RATIO = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
	constexpr float NEAR_PLANE = 0.1f;
	constexpr float FAR_PLANE = 100.0f;

	constexpr float MOUSE_START_X = WINDOW_WIDTH / 2.0f;
	constexpr float MOUSE_START_Y = WINDOW_HEIGHT / 2.0f;

	const glm::vec3 CLEAR_COLOR = glm::vec3(0.2f, 0.3f, 0.3f);
	const glm::vec3 CAMERA_START_POSITION = glm::vec3(0.0f, 0.0f, 3.0f);
}
