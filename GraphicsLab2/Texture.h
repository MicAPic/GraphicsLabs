#pragma once

#include <GL/glew.h>

class Texture {
public:
	explicit Texture(const char* path);
	~Texture();

	void Bind() const;

private:
	GLuint texture;
};
