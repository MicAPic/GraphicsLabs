#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Window.h"
#include "Shader.h"
#include "Texture.h"
#include "Mesh.h"
#include "Constants.h"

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

static const std::vector<GLfloat> CUBE_INDEXED_VERTICES = {
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,

	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 1.0f,

	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 0.0f
};

static const std::vector<GLuint> CUBE_INDICES = {
	 0,  1,  2,   2,  3,  0,
	 4,  5,  6,   6,  7,  4,
	 8,  9, 10,  10, 11,  8,
	12, 13, 14,  14, 15, 12,
	16, 17, 18,  18, 19, 16,
	20, 21, 22,  22, 23, 20
};

static void SetTransformations(const Shader& shader, const glm::mat4& model, const glm::mat4& view, const glm::mat4& projection) {
	GLint modelLoc = glGetUniformLocation(shader.GetProgram(), "model");
	GLint viewLoc = glGetUniformLocation(shader.GetProgram(), "view");
	GLint projLoc = glGetUniformLocation(shader.GetProgram(), "projection");
	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
}

int main() {
	Window window(Const::WINDOW_WIDTH, Const::WINDOW_HEIGHT, Const::WINDOW_TITLE);

	// Задание 1
	//Shader shader("transformed.vs", "transformed.frag");
	//Texture texture("container.jpg");
	//Mesh rectangle(
	//	{
	//		 0.5f,  0.5f, 0.0f,   1.0f, 1.0f,
	//		 0.5f, -0.5f, 0.0f,   1.0f, 0.0f,
	//		-0.5f, -0.5f, 0.0f,   0.0f, 0.0f,
	//		-0.5f,  0.5f, 0.0f,   0.0f, 1.0f
	//	},
	//	{ { 0, 3 }, { 2, 2 } },
	//	{
	//		0, 1, 3,
	//		1, 2, 3
	//	}
	//);

	//while (!window.ShouldClose()) {
	//	window.PollEvents();

	//	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	//	glClear(GL_COLOR_BUFFER_BIT);

	//	shader.Use();
	//	texture.Bind();

	//	glm::mat4 model = glm::mat4(1.0f);
	//	model = glm::rotate(model, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	//	glm::mat4 view = glm::mat4(1.0f);
	//	// Обратите внимание, что мы смещаем сцену в направлении обратном тому, в котором мы хотим переместиться
	//	view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
	//	glm::mat4 projection = glm::perspective(glm::radians(45.0f), (GLfloat)Const::WINDOW_WIDTH / (GLfloat)Const::WINDOW_HEIGHT, 0.1f, 100.0f);
	//	SetTransformations(shader, model, view, projection);

	//	rectangle.Draw();

	//	window.SwapBuffers();
	//}

	// Задание 2
	//glEnable(GL_DEPTH_TEST);

	//Shader shader("transformed.vs", "transformed.frag");
	//Texture texture("container.jpg");
	//Mesh cube(CUBE_VERTICES, { { 0, 3 }, { 2, 2 } });

	//while (!window.ShouldClose()) {
	//	window.PollEvents();

	//	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	//	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//	shader.Use();
	//	texture.Bind();

	//	glm::mat4 model = glm::mat4(1.0f);
	//	model = glm::rotate(model, (GLfloat)glfwGetTime() * glm::radians(20.0f), glm::vec3(0.5f, 1.0f, 0.0f));
	//	glm::mat4 view = glm::mat4(1.0f);
	//	view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
	//	glm::mat4 projection = glm::perspective(glm::radians(45.0f), (GLfloat)Const::WINDOW_WIDTH / (GLfloat)Const::WINDOW_HEIGHT, 0.1f, 100.0f);
	//	SetTransformations(shader, model, view, projection);

	//	cube.Draw();

	//	window.SwapBuffers();
	//}

	// Задание 3
	//glEnable(GL_DEPTH_TEST);

	//Shader shader("transformed.vs", "transformed.frag");
	//Texture texture("container.jpg");
	//Mesh cube(CUBE_INDEXED_VERTICES, { { 0, 3 }, { 2, 2 } }, CUBE_INDICES);

	//while (!window.ShouldClose()) {
	//	window.PollEvents();

	//	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	//	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//	shader.Use();
	//	texture.Bind();

	//	glm::mat4 model = glm::mat4(1.0f);
	//	model = glm::rotate(model, (GLfloat)glfwGetTime() * glm::radians(20.0f), glm::vec3(0.5f, 1.0f, 0.0f));
	//	glm::mat4 view = glm::mat4(1.0f);
	//	view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
	//	glm::mat4 projection = glm::perspective(glm::radians(45.0f), (GLfloat)Const::WINDOW_WIDTH / (GLfloat)Const::WINDOW_HEIGHT, 0.1f, 100.0f);
	//	SetTransformations(shader, model, view, projection);

	//	cube.Draw();

	//	window.SwapBuffers();
	//}

	// Задание 4
	glEnable(GL_DEPTH_TEST);

	Shader shader("animated.vs", "transformed.frag");
	Texture texture("container.jpg");
	Mesh cube(CUBE_INDEXED_VERTICES, { { 0, 3 }, { 2, 2 } }, CUBE_INDICES);

	while (!window.ShouldClose()) {
		window.PollEvents();

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		shader.Use();
		texture.Bind();

		glm::mat4 model = glm::mat4(1.0f);
		model = glm::rotate(model, (GLfloat)glfwGetTime() * glm::radians(20.0f), glm::vec3(0.5f, 1.0f, 0.0f));
		glm::mat4 view = glm::mat4(1.0f);
		view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
		glm::mat4 projection = glm::perspective(glm::radians(45.0f), (GLfloat)Const::WINDOW_WIDTH / (GLfloat)Const::WINDOW_HEIGHT, 0.1f, 100.0f);
		SetTransformations(shader, model, view, projection);

		GLint timeLoc = glGetUniformLocation(shader.GetProgram(), "time");
		glUniform1f(timeLoc, (GLfloat)glfwGetTime());

		cube.Draw();

		window.SwapBuffers();
	}

	return 0;
}
