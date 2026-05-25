#ifndef VBO_CLASS_H
#define VBO_CLASS_H

#include<glad/glad.h>

class VBO
{
public:
	// ID de referencia del Vertex Buffer Object
	GLuint ID;
	// Constructor que genera un Vertex Buffer Object y lo vincula a los vértices
	VBO(GLfloat* vertices, GLsizeiptr size);

	// Enlaza el VBO
	void Bind();
	// Desenlaza el VBO
	void Unbind();
	// Elimina el VBO
	void Delete();
};

#endif