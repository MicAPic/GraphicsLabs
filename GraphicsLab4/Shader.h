#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

class Shader {
public:
	Shader(const GLchar* vertexPath, const GLchar* fragmentPath);
	~Shader();

	void Use() const;

	void SetInt(const GLchar* name, GLint value) const;
	void SetFloat(const GLchar* name, GLfloat value) const;
	void SetVec3(const GLchar* name, GLfloat x, GLfloat y, GLfloat z) const;
	void SetVec3(const GLchar* name, const glm::vec3& value) const;
	void SetMat3(const GLchar* name, const glm::mat3& value) const;
	void SetMat4(const GLchar* name, const glm::mat4& value) const;

private:
	GLuint program;
};
