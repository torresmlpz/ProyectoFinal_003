#version 330 core

// Posiciones/Coordenadas
layout (location = 0) in vec3 aPos;
// Colores
layout (location = 1) in vec3 aColor;
// Coordenadas de Textura
layout (location = 2) in vec2 aTex;


// Envía el color hacia el Fragment Shader
out vec3 color;
// Envía las coordenadas de textura hacia el fragment shader
out vec2 texCoord;

// Matrices de transformación
uniform mat4 camMatrix;
uniform mat4 model; // <-- NUEVA MATRIZ: Controla la traslación/movimiento de los objetos


void main()
{
	// Multiplicación correcta: Primero se traslada el objeto al espacio del mundo (model) 
	// y luego la cámara proyecta la escena a la pantalla (camMatrix)
	gl_Position = camMatrix * model * vec4(aPos, 1.0);
	
	// Asigna los colores desde los Datos de los Vértices a "color"
	color = aColor;
	// Asigna las coordenadas de textura desde los Datos de los Vértices a "texCoord"
	texCoord = aTex;
}