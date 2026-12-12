#include <iostream>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Window.h"
#include "Shader.h"
#include "Texture.h"
#include "Mesh.h"
#include "Camera.h"
#include "Constants.h"

// позиция / нормаль / uv
static const std::vector<GLfloat> CUBE_VERTICES_WITH_NORMALS = {
	-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,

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
	 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,

	-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,

	-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f
};

// позиция / нормаль / uv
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

static void RenderScene(const Shader& shader, const Mesh& cube, const Mesh& ground, const Texture& cubeTexture, const Texture& groundTexture) {
	cubeTexture.Bind();
	for (GLuint i = 0; i < 10; i++) {
		glm::mat4 model = glm::mat4(1.0f);
		model = glm::translate(model, CUBE_POSITIONS[i]);
		GLfloat angle = 20.0f * i;
		model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
		shader.SetMat4("model", model);
		shader.SetMat3("normalMatrix", glm::mat3(glm::transpose(glm::inverse(model))));

		cube.Draw();
	}

	groundTexture.Bind();
	glm::mat4 groundModel = GroundModel();
	shader.SetMat4("model", groundModel);
	shader.SetMat3("normalMatrix", glm::mat3(glm::transpose(glm::inverse(groundModel))));
	ground.Draw();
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

	// Задание 4
	glEnable(GL_DEPTH_TEST);

	window.SetKeyCallback(KeyCallback);
	window.SetCursorPosCallback(MouseCallback);
	window.SetScrollCallback(ScrollCallback);
	window.SetInputMode(GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	Shader shader("shadow_mapping.vs", "shadow_mapping.frag");
	Shader simpleDepthShader("shadow_mapping_depth.vs", "shadow_mapping_depth.frag");
	Texture cubeTexture("container.jpg");
	Texture groundTexture("wood.png");
	Mesh cube(CUBE_VERTICES_WITH_NORMALS, { { 0, 3 }, { 1, 3 }, { 2, 2 } });
	Mesh ground(GROUND_VERTICES_WITH_NORMALS, { { 0, 3 }, { 1, 3 }, { 2, 2 } });

	GLuint depthMapFBO;
	glGenFramebuffers(1, &depthMapFBO);

	GLuint depthMap;
	glGenTextures(1, &depthMap);
	glBindTexture(GL_TEXTURE_2D, depthMap);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, Const::SHADOW_WIDTH, Const::SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER); // против теней за границей / over sampling'a
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	GLfloat borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

	glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
		std::cout << "ERROR::FRAMEBUFFER:: Framebuffer is not complete!" << std::endl;
	}
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	glClearColor(Const::CLEAR_COLOR.r, Const::CLEAR_COLOR.g, Const::CLEAR_COLOR.b, 1.0f);

	shader.Use();

	// солнце
	shader.SetVec3("light.direction", Const::LIGHT_DIRECTION);
	shader.SetVec3("light.ambient", 0.2f, 0.2f, 0.2f);
	shader.SetVec3("light.diffuse", 0.5f, 0.5f, 0.5f);
	shader.SetVec3("light.specular", 1.0f, 1.0f, 1.0f);

	// свойства материала
	shader.SetInt("material.diffuse", 0);
	shader.SetVec3("material.specular", 0.5f, 0.5f, 0.5f);
	shader.SetFloat("material.shininess", 32.0f);

	// карта теней
	shader.SetInt("shadowMap", 1);

	while (!window.ShouldClose()) {
		GLfloat currentFrame = (GLfloat)glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		window.PollEvents();
		DoMovement();

		glm::vec3 lightTarget = camera.Position;
		glm::vec3 lightPos = lightTarget - glm::normalize(Const::LIGHT_DIRECTION) * Const::LIGHT_DISTANCE;
		glm::mat4 lightProjection = glm::ortho(-Const::LIGHT_ORTHO_SIZE, Const::LIGHT_ORTHO_SIZE, -Const::LIGHT_ORTHO_SIZE, Const::LIGHT_ORTHO_SIZE, Const::LIGHT_NEAR_PLANE, Const::LIGHT_FAR_PLANE);
		glm::mat4 lightView = glm::lookAt(lightPos, lightTarget, glm::vec3(0.0f, 1.0f, 0.0f));
		glm::mat4 lightSpaceMatrix = lightProjection * lightView;

		// против мерцания теней при движении камеры
		// украл отсюда: https://learn.microsoft.com/en-us/windows/win32/dxtecharts/common-techniques-to-improve-shadow-depth-maps
		glm::vec4 shadowOrigin = lightSpaceMatrix * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f); // мировое начало координат в NDC солнца
		shadowOrigin *= Const::SHADOW_WIDTH / 2.0f;                                    // NDC в тексели
		glm::vec4 roundOffset = (glm::round(shadowOrigin) - shadowOrigin) * (2.0f / Const::SHADOW_WIDTH); // остаток до целого текселя, обратно в NDC
		lightProjection[3][0] += roundOffset.x;
		lightProjection[3][1] += roundOffset.y;
		lightSpaceMatrix = lightProjection * lightView;
		//

		simpleDepthShader.Use();
		simpleDepthShader.SetMat4("lightSpaceMatrix", lightSpaceMatrix);

		glViewport(0, 0, Const::SHADOW_WIDTH, Const::SHADOW_HEIGHT);
		glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
		glClear(GL_DEPTH_BUFFER_BIT);
		glEnable(GL_CULL_FACE); // против питер-пэннинга
		glCullFace(GL_FRONT);
		glActiveTexture(GL_TEXTURE0);
		RenderScene(simpleDepthShader, cube, ground, cubeTexture, groundTexture);
		glCullFace(GL_BACK);
		glDisable(GL_CULL_FACE);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		glViewport(0, 0, Const::WINDOW_WIDTH, Const::WINDOW_HEIGHT);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		shader.Use();
		shader.SetVec3("viewPos", camera.Position);
		shader.SetMat4("lightSpaceMatrix", lightSpaceMatrix);

		glm::mat4 view = camera.GetViewMatrix();
		glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), Const::ASPECT_RATIO, Const::NEAR_PLANE, Const::FAR_PLANE);
		shader.SetMat4("view", view);
		shader.SetMat4("projection", projection);

		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, depthMap);
		glActiveTexture(GL_TEXTURE0);
		RenderScene(shader, cube, ground, cubeTexture, groundTexture);

		window.SwapBuffers();
	}

	glDeleteFramebuffers(1, &depthMapFBO);
	glDeleteTextures(1, &depthMap);

	return 0;
}
