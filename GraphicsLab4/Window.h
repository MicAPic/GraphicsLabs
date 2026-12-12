#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>

class Window {
public:
	Window(int width, int height, const char* title);
	~Window();

	bool ShouldClose() const;
	void PollEvents();
	void SwapBuffers();

	void SetKeyCallback(GLFWkeyfun callback);
	void SetCursorPosCallback(GLFWcursorposfun callback);
	void SetScrollCallback(GLFWscrollfun callback);
	void SetInputMode(int mode, int value);

private:
	GLFWwindow* window;

	static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
};
