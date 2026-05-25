#ifndef TEXTURE_CLASS_H
#define TEXTURE_CLASS_H

#include<glad/glad.h>
#include<stb/stb_image.h>

#include"shaderClass.h"

class Texture
{
public:
	GLuint ID;
	GLenum type;
	Texture(const char* image, GLenum texType, GLenum slot, GLenum format, GLenum pixelType);

	// Asigna una unidad de textura a una textura
	void texUnit(Shader& shader, const char* uniform, GLuint unit);
	// Enlaza una textura
	void Bind();
	// Desenlaza una textura
	void Unbind();
	// Elimina una textura
	void Delete();
};
#endif