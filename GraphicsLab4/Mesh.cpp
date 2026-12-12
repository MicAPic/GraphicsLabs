#include "Mesh.h"

Mesh::Mesh(const std::vector<GLfloat>& vertices, const std::vector<VertexAttribute>& attributes, const std::vector<GLuint>& indices)
	: EBO(0), indexCount(static_cast<GLsizei>(indices.size())) {
	GLint floatsPerVertex = 0;
	for (const VertexAttribute& attribute : attributes) {
		floatsPerVertex += attribute.size;
	}
	vertexCount = static_cast<GLsizei>(vertices.size() / floatsPerVertex);

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GLfloat), vertices.data(), GL_STATIC_DRAW);

	if (indexCount > 0) {
		glGenBuffers(1, &EBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);
	}

	const GLsizei stride = static_cast<GLsizei>(floatsPerVertex * sizeof(GLfloat));
	GLint offset = 0;
	for (const VertexAttribute& attribute : attributes) {
		glVertexAttribPointer(attribute.location, attribute.size, GL_FLOAT, GL_FALSE, stride, (GLvoid*)(offset * sizeof(GLfloat)));
		glEnableVertexAttribArray(attribute.location);
		offset += attribute.size;
	}

	glBindVertexArray(0);
}

Mesh::~Mesh() {
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	if (EBO != 0) {
		glDeleteBuffers(1, &EBO);
	}
}

void Mesh::Draw() const {
	glBindVertexArray(VAO);
	if (indexCount > 0) {
		glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
	}
	else {
		glDrawArrays(GL_TRIANGLES, 0, vertexCount);
	}
	glBindVertexArray(0);
}
