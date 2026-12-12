#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Window.h"
#include "Shader.h"
#include "Texture.h"
#include "Mesh.h"
#include "Camera.h"
#include "Constants.h"

// позиция / uv
static const std::vector<GLfloat> CUBE_VERTICES = {
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f
};

// позиция / нормаль / uv
static const std::vector<GLfloat> CUBE_VERTICES_WITH_NORMALS = {
	-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
	 0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,

	-0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,

	-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
	-0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
	-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
	-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

	 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

	-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,

	-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f
};

// позиция / uv
static const std::vector<GLfloat> GROUND_VERTICES = {
	-0.5f, 0.0f, -0.5f,   0.0f, 10.0f,
	 0.5f, 0.0f, -0.5f,  10.0f, 10.0f,
	 0.5f, 0.0f,  0.5f,  10.0f,  0.0f,
	 0.5f, 0.0f,  0.5f,  10.0f,  0.0f,
	-0.5f, 0.0f,  0.5f,   0.0f,  0.0f,
	-0.5f, 0.0f, -0.5f,   0.0f, 10.0f
};

static const std::vector<GLfloat> GROUND_VERTICES_WITH_NORMALS = {
	-0.5f, 0.0f, -0.5f,  0.0f, 1.0f, 0.0f,   0.0f, 10.0f,
	 0.5f, 0.0f, -0.5f,  0.0f, 1.0f, 0.0f,  10.0f, 10.0f,
	 0.5f, 0.0f,  0.5f,  0.0f, 1.0f, 0.0f,  10.0f,  0.0f,
	 0.5f, 0.0f,  0.5f,  0.0f, 1.0f, 0.0f,  10.0f,  0.0f,
	-0.5f, 0.0f,  0.5f,  0.0f, 1.0f, 0.0f,   0.0f,  0.0f,
	-0.5f, 0.0f, -0.5f,  0.0f, 1.0f, 0.0f,   0.0f, 10.0f
};

static const glm::vec3 CUBE_POSITIONS[] = {
	glm::vec3( 0.0f,  0.0f,  0.0f),
	glm::vec3( 2.0f,  5.0f, -15.0f),
	glm::vec3(-1.5f, -2.2f, -2.5f),
	glm::vec3(-3.8f, -2.0f, -12.3f),
	glm::vec3( 2.4f, -0.4f, -3.5f),
	glm::vec3(-1.7f,  3.0f, -7.5f),
	glm::vec3( 1.3f, -2.0f, -2.5f),
	glm::vec3( 1.5f,  2.0f, -2.5f),
	glm::vec3( 1.5f,  0.2f, -1.5f),
	glm::vec3(-1.3f,  1.0f, -1.5f)
};

static glm::mat4 GroundModel() {
	glm::mat4 model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(0.0f, -3.0f, -6.0f));
	model = glm::scale(model, glm::vec3(30.0f, 1.0f, 30.0f));
	return model;
}

static Camera camera(Const::CAMERA_START_POSITION);
static bool keys[1024];
static GLfloat lastX = Const::MOUSE_START_X, lastY = Const::MOUSE_START_Y;
static bool firstMouse = true;

static GLfloat deltaTime = 0.0f;
static GLfloat lastFrame = 0.0f;

static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode) {
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, GL_TRUE);
	}
	if (key >= 0 && key < 1024) {
		if (action == GLFW_PRESS)
			keys[key] = true;
		else if (action == GLFW_RELEASE)
			keys[key] = false;
	}
}

static void MouseCallback(GLFWwindow* window, double xpos, double ypos) {
	if (firstMouse) {
		lastX = (GLfloat)xpos;
		lastY = (GLfloat)ypos;
		firstMouse = false;
	}

	GLfloat xoffset = (GLfloat)xpos - lastX;
	GLfloat yoffset = lastY - (GLfloat)ypos;
	lastX = (GLfloat)xpos;
	lastY = (GLfloat)ypos;

	camera.ProcessMouseMovement(xoffset, yoffset);
}

static void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
	camera.ProcessMouseScroll((GLfloat)yoffset);
}

static void DoMovement() {
	if (keys[GLFW_KEY_W])
		camera.ProcessKeyboard(FORWARD, deltaTime);
	if (keys[GLFW_KEY_S])
		camera.ProcessKeyboard(BACKWARD, deltaTime);
	if (keys[GLFW_KEY_A])
		camera.ProcessKeyboard(LEFT, deltaTime);
	if (keys[GLFW_KEY_D])
		camera.ProcessKeyboard(RIGHT, deltaTime);
}

int main() {
	Window window(Const::WINDOW_WIDTH, Const::WINDOW_HEIGHT, Const::WINDOW_TITLE);

	// Задание 1
	//glEnable(GL_DEPTH_TEST);

	//Shader shader("transformed.vs", "transformed.frag");
	//Texture cubeTexture("container.jpg");
	//Texture groundTexture("wood.png");
	//Mesh cube(CUBE_VERTICES, { { 0, 3 }, { 2, 2 } });
	//Mesh ground(GROUND_VERTICES, { { 0, 3 }, { 2, 2 } });

	//while (!window.ShouldClose()) {
	//	window.PollEvents();

	//	glClearColor(Const::CLEAR_COLOR.r, Const::CLEAR_COLOR.g, Const::CLEAR_COLOR.b, 1.0f);
	//	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//	shader.Use();

	//	glm::mat4 view = glm::lookAt(Const::CAMERA_START_POSITION, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	//	glm::mat4 projection = glm::perspective(glm::radians(Const::FOV), Const::ASPECT_RATIO, Const::NEAR_PLANE, Const::FAR_PLANE);
	//	shader.SetMat4("view", view);
	//	shader.SetMat4("projection", projection);

	//	cubeTexture.Bind();
	//	for (GLuint i = 0; i < 10; i++) {
	//		glm::mat4 model = glm::mat4(1.0f);
	//		model = glm::translate(model, CUBE_POSITIONS[i]);
	//		GLfloat angle = 20.0f * i;
	//		model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
	//		shader.SetMat4("model", model);

	//		cube.Draw();
	//	}

	//	groundTexture.Bind();
	//	shader.SetMat4("model", GroundModel());
	//	ground.Draw();

	//	window.SwapBuffers();
	//}

	// Задание 2
	//glEnable(GL_DEPTH_TEST);

	//window.SetKeyCallback(KeyCallback);
	//window.SetCursorPosCallback(MouseCallback);
	//window.SetScrollCallback(ScrollCallback);
	//window.SetInputMode(GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	//Shader shader("transformed.vs", "transformed.frag");
	//Texture cubeTexture("container.jpg");
	//Texture groundTexture("wood.png");
	//Mesh cube(CUBE_VERTICES, { { 0, 3 }, { 2, 2 } });
	//Mesh ground(GROUND_VERTICES, { { 0, 3 }, { 2, 2 } });

	//while (!window.ShouldClose()) {
	//	GLfloat currentFrame = (GLfloat)glfwGetTime();
	//	deltaTime = currentFrame - lastFrame;
	//	lastFrame = currentFrame;

	//	window.PollEvents();
	//	DoMovement();

	//	glClearColor(Const::CLEAR_COLOR.r, Const::CLEAR_COLOR.g, Const::CLEAR_COLOR.b, 1.0f);
	//	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//	shader.Use();

	//	glm::mat4 view = camera.GetViewMatrix();
	//	glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), Const::ASPECT_RATIO, Const::NEAR_PLANE, Const::FAR_PLANE);
	//	shader.SetMat4("view", view);
	//	shader.SetMat4("projection", projection);

	//	cubeTexture.Bind();
	//	for (GLuint i = 0; i < 10; i++) {
	//		glm::mat4 model = glm::mat4(1.0f);
	//		model = glm::translate(model, CUBE_POSITIONS[i]);
	//		GLfloat angle = 20.0f * i;
	//		model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
	//		shader.SetMat4("model", model);

	//		cube.Draw();
	//	}

	//	groundTexture.Bind();
	//	shader.SetMat4("model", GroundModel());
	//	ground.Draw();

	//	window.SwapBuffers();
	//}

	// Задание 3
	glEnable(GL_DEPTH_TEST);

	window.SetKeyCallback(KeyCallback);
	window.SetCursorPosCallback(MouseCallback);
	window.SetScrollCallback(ScrollCallback);
	window.SetInputMode(GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	Shader lightingShader("lighting.vs", "lighting.frag");
	Texture cubeTexture("container.jpg");
	Texture groundTexture("wood.png");
	Mesh cube(CUBE_VERTICES_WITH_NORMALS, { { 0, 3 }, { 1, 3 }, { 2, 2 } });
	Mesh ground(GROUND_VERTICES_WITH_NORMALS, { { 0, 3 }, { 1, 3 }, { 2, 2 } });

	while (!window.ShouldClose()) {
		GLfloat currentFrame = (GLfloat)glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		window.PollEvents();
		DoMovement();

		glClearColor(Const::CLEAR_COLOR.r, Const::CLEAR_COLOR.g, Const::CLEAR_COLOR.b, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		lightingShader.Use();
		lightingShader.SetVec3("viewPos", camera.Position);

		// солнце
		lightingShader.SetVec3("light.direction", -0.2f, -1.0f, -0.3f);
		lightingShader.SetVec3("light.ambient", 0.2f, 0.2f, 0.2f);
		lightingShader.SetVec3("light.diffuse", 0.5f, 0.5f, 0.5f);
		lightingShader.SetVec3("light.specular", 1.0f, 1.0f, 1.0f);

		// свойства материала
		lightingShader.SetInt("material.diffuse", 0);
		lightingShader.SetVec3("material.specular", 0.5f, 0.5f, 0.5f);
		lightingShader.SetFloat("material.shininess", 32.0f);

		glm::mat4 view = camera.GetViewMatrix();
		glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), Const::ASPECT_RATIO, Const::NEAR_PLANE, Const::FAR_PLANE);
		lightingShader.SetMat4("view", view);
		lightingShader.SetMat4("projection", projection);

		glActiveTexture(GL_TEXTURE0);
		cubeTexture.Bind();
		for (GLuint i = 0; i < 10; i++) {
			glm::mat4 model = glm::mat4(1.0f);
			model = glm::translate(model, CUBE_POSITIONS[i]);
			GLfloat angle = 20.0f * i;
			model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
			lightingShader.SetMat4("model", model);

			cube.Draw();
		}

		groundTexture.Bind();
		lightingShader.SetMat4("model", GroundModel());
		ground.Draw();

		window.SwapBuffers();
	}

	return 0;
}
