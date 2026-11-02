#include "Mesh.h"
#include <numeric>

Mesh::Mesh(const std::vector<GLfloat>& vertices, const std::vector<GLint>& attributeSizes, const std::vector<GLuint>& indices)
	: indexCount(static_cast<GLsizei>(indices.size())) {
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GLfloat), vertices.data(), GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);

	const GLsizei stride = static_cast<GLsizei>(std::accumulate(attributeSizes.begin(), attributeSizes.end(), 0) * sizeof(GLfloat));
	GLint offset = 0;
	for (GLuint i = 0; i < attributeSizes.size(); i++) {
		glVertexAttribPointer(i, attributeSizes[i], GL_FLOAT, GL_FALSE, stride, (GLvoid*)(offset * sizeof(GLfloat)));
		glEnableVertexAttribArray(i);
		offset += attributeSizes[i];
	}

	glBindVertexArray(0);
}

Mesh::~Mesh() {
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
}

void Mesh::Draw() const {
	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
	glBindVertexArray(0);
}
