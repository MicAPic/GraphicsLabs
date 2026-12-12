#pragma once

#include <vector>
#include <GL/glew.h>

struct VertexAttribute {
	GLuint location;
	GLint size;
};

class Mesh {
public:
	Mesh(const std::vector<GLfloat>& vertices, const std::vector<VertexAttribute>& attributes, const std::vector<GLuint>& indices = {});
	~Mesh();

	void Draw() const;

private:
	GLuint VAO, VBO, EBO;
	GLsizei vertexCount;
	GLsizei indexCount;
};
