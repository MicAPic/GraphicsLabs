#pragma once

#include <vector>
#include <GL/glew.h>

class Mesh {
public:
	Mesh(const std::vector<GLfloat>& vertices, const std::vector<GLint>& attributeSizes, const std::vector<GLuint>& indices);
	~Mesh();

	void Draw() const;

private:
	GLuint VAO, VBO, EBO;
	GLsizei indexCount;
};
