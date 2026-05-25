#include"VAO.h"

// Constructor que genera un ID para el VAO
VAO::VAO()
{
	glGenVertexArrays(1, &ID);
}

// Vincula un atributo de VBO como una posición o color al VAO
void VAO::LinkAttrib(VBO& VBO, GLuint layout, GLuint numComponents, GLenum type, GLsizeiptr stride, void* offset)
{
	VBO.Bind();
	glVertexAttribPointer(layout, numComponents, type, GL_FALSE, stride, offset);
	glEnableVertexAttribArray(layout);
	VBO.Unbind();
}

// Enlaza el VAO
void VAO::Bind()
{
	glBindVertexArray(ID);
}

// Desenlaza el VAO
void VAO::Unbind()
{
	glBindVertexArray(0);
}

// Elimina el VAO
void VAO::Delete()
{
	glDeleteVertexArrays(1, &ID);
}