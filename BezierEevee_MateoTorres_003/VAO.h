#ifndef VAO_CLASS_H
#define VAO_CLASS_H

#include<glad/glad.h>
#include"VBO.h"

class VAO
{
public:
	// ID de referencia para el Vertex Array Object
	GLuint ID;
	// Constructor que genera un ID para el VAO
	VAO();

	// Vincula un atributo de VBO como una posición o color al VAO
	void LinkAttrib(VBO& VBO, GLuint layout, GLuint numComponents, GLenum type, GLsizeiptr stride, void* offset);
	// Enlaza el VAO
	void Bind();
	// Desenlaza el VAO
	void Unbind();
	// Elimina el VAO
	void Delete();
};

#endif