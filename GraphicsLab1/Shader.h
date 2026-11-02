#pragma once

#include <GL/glew.h>

class Shader {
public:
	Shader(const GLchar* vertexPath, const GLchar* fragmentPath);
	~Shader();

	void Use() const;

private:
	GLuint program;
};
