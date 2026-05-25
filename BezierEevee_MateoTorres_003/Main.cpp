// DAVID MATEO TORRES LÓPEZ - 6000949 - PROYECTO FINAL COMPUTACIÓN GRÁFICA

#include<filesystem>
namespace fs = std::filesystem;

#include<iostream>
#include<vector>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<stb/stb_image.h>
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>

#include"Texture.h"
#include"shaderClass.h"
#include"VAO.h"
#include"VBO.h"
#include"EBO.h"
#include"Camera.h"


const unsigned int width = 800;
const unsigned int height = 800;


// Coordenadas de los vértices
GLfloat vertices[] =
{ //     COORDENADAS   /        COLORES     /   CoordenadasTexturas  //
	// Cara frontal
	-0.5f, -0.5f,  0.5f,     0.83f, 0.70f, 0.44f,   0.0f, 0.0f,
	0.5f, -0.5f,  0.5f,     0.83f, 0.70f, 0.44f,   1.0f, 0.0f,
	0.5f,  0.5f,  0.5f,     0.83f, 0.70f, 0.44f,   1.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,     0.83f, 0.70f, 0.44f,   0.0f, 1.0f,
	// Cara trasera
	-0.5f, -0.5f, -0.5f,     0.83f, 0.70f, 0.44f,   0.0f, 0.0f,
	0.5f, -0.5f, -0.5f,     0.83f, 0.70f, 0.44f,   1.0f, 0.0f,
	0.5f,  0.5f, -0.5f,     0.83f, 0.70f, 0.44f,   1.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,     0.83f, 0.70f, 0.44f,   0.0f, 1.0f,
	// Cara superior
	-0.5f,  0.5f,  0.5f,     0.83f, 0.70f, 0.44f,   0.0f, 0.0f,
	0.5f,  0.5f,  0.5f,     0.83f, 0.70f, 0.44f,   1.0f, 0.0f,
	0.5f,  0.5f, -0.5f,     0.83f, 0.70f, 0.44f,   1.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,     0.83f, 0.70f, 0.44f,   0.0f, 1.0f,
	// Cara inferior
	-0.5f, -0.5f, -0.5f,     0.83f, 0.70f, 0.44f,   0.0f, 0.0f,
	0.5f, -0.5f, -0.5f,     0.83f, 0.70f, 0.44f,   1.0f, 0.0f,
	0.5f, -0.5f,  0.5f,     0.83f, 0.70f, 0.44f,   1.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,     0.83f, 0.70f, 0.44f,   0.0f, 1.0f,
	// Cara derecha
	0.5f, -0.5f,  0.5f,     0.83f, 0.70f, 0.44f,   0.0f, 0.0f,
	0.5f, -0.5f, -0.5f,     0.83f, 0.70f, 0.44f,   1.0f, 0.0f,
	0.5f,  0.5f, -0.5f,     0.83f, 0.70f, 0.44f,   1.0f, 1.0f,
	0.5f,  0.5f,  0.5f,     0.83f, 0.70f, 0.44f,   0.0f, 1.0f,
	// Cara izquierda
	-0.5f, -0.5f, -0.5f,     0.83f, 0.70f, 0.44f,   0.0f, 0.0f,
	-0.5f, -0.5f,  0.5f,     0.83f, 0.70f, 0.44f,   1.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,     0.83f, 0.70f, 0.44f,   1.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,     0.83f, 0.70f, 0.44f,   0.0f, 1.0f
};

// Índices para el Orden de los Vértices
GLuint indices[] =
{
	0, 1, 2, 0, 2, 3,       // Frontal
	4, 5, 6, 4, 6, 7,       // Trasera
	8, 9, 10, 8, 10, 11,    // Superior
	12, 13, 14, 12, 14, 15, // Inferior
	16, 17, 18, 16, 18, 19, // Derecha
	20, 21, 22, 20, 22, 23  // Izquierda
};



int main()
{
	// Inicializar GLFW
	glfwInit();

	// Decirle a GLFW cuál versión de OpenGL estamos usando
	// Usamos OpenGL 3.3
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	// Decirle a GLFW que estamos usando el perfil CORE
	// Eso significa que solo tenemos las funciones modernas
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// Crear un objeto GLFWwindow de 900 por 900 píxeles, nombrándolo "OpenGL"
	GLFWwindow* window = glfwCreateWindow(900, 900, "OpenGL", NULL, NULL);
	// Verificación de errores en caso de que falle la creación de la ventana
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	// Introducir la ventana en el contexto actual
	glfwMakeContextCurrent(window);

	// Cargar GLAD para que configure OpenGL
	gladLoadGL();
	// Especificar el viewport de OpenGL en la ventana
	// En este caso el viewport va desde x = 0, y = 0, hasta x = 800, y = 800
	glViewport(0, 0, width, height);



	// Genera el objeto Shader usando los shaders default.vert y default.frag
	Shader shaderProgram("default.vert", "default.frag");



	// Genera el Vertex Array Object y lo enlaza
	VAO VAO1;
	VAO1.Bind();

	// Genera el Vertex Buffer Object y lo vincula a los vértices
	VBO VBO1(vertices, sizeof(vertices));
	// Genera el Element Buffer Object y lo vincula a los índices
	EBO EBO1(indices, sizeof(indices));

	// Vincula los atributos del VBO como coordenadas y colores al VAO
	VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, 8 * sizeof(float), (void*)0);
	VAO1.LinkAttrib(VBO1, 1, 3, GL_FLOAT, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	VAO1.LinkAttrib(VBO1, 2, 2, GL_FLOAT, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	// Desenlazar todo para prevenir que se modifiquen accidentalmente
	VAO1.Unbind();
	VBO1.Unbind();
	EBO1.Unbind();

	// Curva de Bézier

	// Definir los 4 puntos de control para la trayectoria
	glm::vec3 p0 = glm::vec3(-3.0f, 0.0f, -2.0f); // inicio izquierda fondo
	glm::vec3 p1 = glm::vec3(-1.5f, 2.5f, 1.0f); // curva hacia arriba frente
	glm::vec3 p2 = glm::vec3(1.5f, -2.5f, -1.0f); // curva hacia abajo fondo
	glm::vec3 p3 = glm::vec3(3.0f, 0.0f, 2.0f); // fin derecha frente

	const int NUM_POINTS_CURVE = 100;
	std::vector<glm::vec3> CurveVertex;

	// Bucle matemático para interpolar la curva polinomial cúbica
	for (int i = 0; i <= NUM_POINTS_CURVE; i++)
	{
		float t = (float)i / (float)NUM_POINTS_CURVE;
		float u = 1.0f - t;

		// Fórmula de Bézier Cúbica
		glm::vec3 point = (u * u * u) * p0 + (3.0f * u * u * t) * p1 + (3.0f * u * t * t) * p2 + (t * t * t) * p3;
		CurveVertex.push_back(point);
	}

	// Instancias de VAO y VBO para la línea usando las clases nativas
	VAO vaoLine;
	vaoLine.Bind();

	VBO vboLine((GLfloat*)CurveVertex.data(), CurveVertex.size() * sizeof(glm::vec3));

	vaoLine.LinkAttrib(vboLine, 0, 3, GL_FLOAT, sizeof(glm::vec3), (void*)0);

	vaoLine.Unbind();
	vboLine.Unbind();



	/*
	* Estoy haciendo esto de la ruta relativa para centralizar todos los recursos en una sola carpeta y no
	* duplicarlos entre las carpetas de los tutoriales. Puedes simplemente copiar y pegar los recursos desde la carpeta
	* 'Resources' y luego dar una ruta relativa desde esta carpeta hacia cualquier recurso que quieras obtener.
	* También ten en cuenta que esto requiere C++17, así que ve a Propiedades del Proyecto, C/C++, Lenguaje, y selecciona C++17
	*/
	std::string parentDir = (fs::current_path().fs::path::parent_path()).string();
	std::string texPath = "/Resources/Eevee/";

	// Textura
	Texture brickTex((parentDir + texPath + "eevee512.png").c_str(), GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
	brickTex.texUnit(shaderProgram, "tex0", 0);

	// Código original del tutorial
	/*Texture brickTex("brick.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
	brickTex.texUnit(shaderProgram, "tex0", 0);*/

	// Activa el Depth Buffer (Prueba de Profundidad)
	glEnable(GL_DEPTH_TEST);

	// Posición inicial de la cámara
	Camera camera(width, height, glm::vec3(0.0f, 0.0f, 2.0f));

	// Lapso de tiempo / Duración del trayecto
	float durationTravel = 5.0f;

	// Bucle principal while
	while (!glfwWindowShouldClose(window))
	{
		// Especificar el color del fondo
		glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
		// Limpiar el back buffer y el depth buffer
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		// Indicar a OpenGL qué Programa de Shader queremos usar
		shaderProgram.Activate();

		camera.Inputs(window);
		camera.Matrix(45.0f, 0.1f, 100.0f, shaderProgram, "camMatrix");

		// Cálculo de la posición sobre la curva
		float currentTime = glfwGetTime();
		float t_move = fmod(currentTime / durationTravel, 1.0f);
		float u_move = 1.0f - t_move;

		// Ecuación polinomial de Bézier para determinar el punto preciso en este instante de tiempo
		glm::vec3 positionCube = (u_move * u_move * u_move) * p0 + (3.0f * u_move * u_move * t_move) * p1 + (3.0f * u_move * t_move * t_move) * p2 + (t_move * t_move * t_move) * p3;

		// Vincula la textura para que aparezca en el renderizado
		brickTex.Bind();
		// Vincular el VAO para que OpenGL sepa cómo usarlo
		VAO1.Bind();

		glm::mat4 modelCube = glm::mat4(1.0f);
		modelCube = glm::translate(modelCube, positionCube);

		glUniformMatrix4fv(glGetUniformLocation(shaderProgram.ID, "model"), 1, GL_FALSE, glm::value_ptr(modelCube));

		// Dibujar primitivas, número de índices, tipo de datos de los índices, índice de los índices
		glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(int), GL_UNSIGNED_INT, 0);

		// Renderizado de la nueva curva de Bézier
		glLineWidth(3.0f);
		vaoLine.Bind();

		glm::mat4 modelLine = glm::mat4(1.0f);
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram.ID, "model"), 1, GL_FALSE, glm::value_ptr(modelLine));

		glDrawArrays(GL_LINE_STRIP, 0, CurveVertex.size());
		vaoLine.Unbind();

		// Intercambiar el back buffer con el front buffer
		glfwSwapBuffers(window);
		// Encargarse de todos los eventos de GLFW
		glfwPollEvents();
	}



	// Eliminar todos los objetos que hemos creado
	VAO1.Delete();
	VBO1.Delete();
	EBO1.Delete();
	vaoLine.Delete();
	vboLine.Delete();
	brickTex.Delete();
	shaderProgram.Delete();
	// Eliminar la ventana antes de terminar el programa
	glfwDestroyWindow(window);
	// Terminar GLFW antes de terminar el programa
	glfwTerminate();
	return 0;
}