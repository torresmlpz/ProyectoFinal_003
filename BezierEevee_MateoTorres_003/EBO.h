#ifndef EBO_CLASS_H
#define EBO_CLASS_H

#include<glad/glad.h>

class EBO
{
public:
	// Referencia del ID del Elements Buffer Object
	GLuint ID;
	// Constructor que genera un Elements Buffer Object y lo vincula a los índices
	EBO(GLuint* indices, GLsizeiptr size);

	// Enlaza el EBO
	void Bind();
	// Desenlaza el EBO
	void Unbind();
	// Elimina el EBO
	void Delete();
};

#endif