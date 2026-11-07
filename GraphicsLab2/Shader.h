#pragma once

#include <GL/glew.h>

class Shader {
public:
	Shader(const GLchar* vertexPath, const GLchar* fragmentPath);
	~Shader();

	void Use() const;
	GLuint GetProgram() const;

private:
	GLuint program;
};
