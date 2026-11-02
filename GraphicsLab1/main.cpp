#include <cmath>
#include "Window.h"
#include "Shader.h"
#include "Texture.h"
#include "Mesh.h"
#include "Constants.h"

static void ClearBackground(float time) {
	GLfloat red = std::sin(time) / 2 + 0.5f;
	GLfloat green = std::sin(time + 2.0f) / 2 + 0.5f;
	GLfloat blue = std::sin(time + 4.0f) / 2 + 0.5f;
	glClearColor(red, green, blue, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);
}

int main() {
	Window window(Const::WINDOW_WIDTH, Const::WINDOW_HEIGHT, Const::WINDOW_TITLE);

	// Задание 1
	//while (!window.ShouldClose()) {
	//	window.PollEvents();

	//	ClearBackground(static_cast<float>(glfwGetTime()));

	//	window.SwapBuffers();
	//}

	// Задание 2
	//Shader shader("triangle.vs", "triangle.frag");
	//Mesh triangle(
	//	{
	//		-0.5f, -0.5f, 0.0f,
	//		 0.5f, -0.5f, 0.0f,
	//		 0.0f,  0.5f, 0.0f
	//	},
	//	{ 3 },
	//	{ 0, 1, 2 }
	//);

	//while (!window.ShouldClose()) {
	//	window.PollEvents();

	//	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	//	glClear(GL_COLOR_BUFFER_BIT);

	//	shader.Use();
	//	triangle.Draw();

	//	window.SwapBuffers();
	//}

	// Задание 3
	//Shader shader("colored.vs", "colored.frag");
	//Mesh triangle(
	//	{
	//		 0.5f, -0.5f, 0.0f,   1.0f, 0.0f, 0.0f,
	//		-0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,
	//		 0.0f,  0.5f, 0.0f,   0.0f, 0.0f, 1.0f
	//	},
	//	{ 3, 3 },
	//	{ 0, 1, 2 }
	//);

	//while (!window.ShouldClose()) {
	//	window.PollEvents();

	//	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	//	glClear(GL_COLOR_BUFFER_BIT);

	//	shader.Use();
	//	triangle.Draw();

	//	window.SwapBuffers();
	//}

	// Задание 4
	//Shader shader("textured.vs", "textured.frag");
	//Texture texture("container.jpg");
	//Mesh rectangle(
	//	{
	//		 0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,
	//		 0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
	//		-0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,
	//		-0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f
	//	},
	//	{ 3, 3, 2 },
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
	//	rectangle.Draw();

	//	window.SwapBuffers();
	//}

	return 0;
}
