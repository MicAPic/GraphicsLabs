#include "Shader.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <glm/gtc/type_ptr.hpp>

namespace {

std::string ReadFile(const GLchar* path) {
	std::ifstream file;
	file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try {
		file.open(path);
		std::stringstream stream;
		stream << file.rdbuf();
		return stream.str();
	}
	catch (const std::ifstream::failure&) {
		std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ: " << path << std::endl;
		return "";
	}
}

GLuint Compile(GLenum type, const GLchar* path) {
	std::string code = ReadFile(path);
	const GLchar* source = code.c_str();

	GLuint shader = glCreateShader(type);
	glShaderSource(shader, 1, &source, nullptr);
	glCompileShader(shader);

	GLint success;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		GLchar infoLog[512];
		glGetShaderInfoLog(shader, 512, nullptr, infoLog);
		std::cout << "ERROR::SHADER::COMPILATION_FAILED: " << path << "\n" << infoLog << std::endl;
	}
	return shader;
}

}

Shader::Shader(const GLchar* vertexPath, const GLchar* fragmentPath) {
	GLuint vertex = Compile(GL_VERTEX_SHADER, vertexPath);
	GLuint fragment = Compile(GL_FRAGMENT_SHADER, fragmentPath);

	program = glCreateProgram();
	glAttachShader(program, vertex);
	glAttachShader(program, fragment);
	glLinkProgram(program);

	GLint success;
	glGetProgramiv(program, GL_LINK_STATUS, &success);
	if (!success) {
		GLchar infoLog[512];
		glGetProgramInfoLog(program, 512, nullptr, infoLog);
		std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
	}

	glDeleteShader(vertex);
	glDeleteShader(fragment);
}

Shader::~Shader() {
	glDeleteProgram(program);
}

void Shader::Use() const {
	glUseProgram(program);
}

void Shader::SetInt(const GLchar* name, GLint value) const {
	glUniform1i(glGetUniformLocation(program, name), value);
}

void Shader::SetFloat(const GLchar* name, GLfloat value) const {
	glUniform1f(glGetUniformLocation(program, name), value);
}

void Shader::SetVec3(const GLchar* name, GLfloat x, GLfloat y, GLfloat z) const {
	glUniform3f(glGetUniformLocation(program, name), x, y, z);
}

void Shader::SetVec3(const GLchar* name, const glm::vec3& value) const {
	glUniform3fv(glGetUniformLocation(program, name), 1, glm::value_ptr(value));
}

void Shader::SetMat3(const GLchar* name, const glm::mat3& value) const {
	glUniformMatrix3fv(glGetUniformLocation(program, name), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::SetMat4(const GLchar* name, const glm::mat4& value) const {
	glUniformMatrix4fv(glGetUniformLocation(program, name), 1, GL_FALSE, glm::value_ptr(value));
}
