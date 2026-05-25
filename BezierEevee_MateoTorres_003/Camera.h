#ifndef CAMERA_CLASS_H
#define CAMERA_CLASS_H

#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<glm/gtx/rotate_vector.hpp>
#include<glm/gtx/vector_angle.hpp>

#include"shaderClass.h"

class Camera
{
public:
	// Almacena los vectores principales de la cámara
	glm::vec3 Position;
	glm::vec3 Orientation = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);

	// Evita que la cámara dé un salto brusco al hacer el primer clic izquierdo
	bool firstClick = true;

	// Almacena el ancho y el alto de la ventana
	int width;
	int height;

	// Ajusta la velocidad de la cámara y su sensibilidad al mirar alrededor
	float speed = 0.1f;
	float sensitivity = 100.0f;

	// Constructor de la cámara para configurar los valores iniciales
	Camera(int width, int height, glm::vec3 position);

	// Actualiza y exporta la matriz de la cámara al Vertex Shader
	void Matrix(float FOVdeg, float nearPlane, float farPlane, Shader& shader, const char* uniform);
	// Maneja las entradas de control de la cámara
	void Inputs(GLFWwindow* window);
};
#endif