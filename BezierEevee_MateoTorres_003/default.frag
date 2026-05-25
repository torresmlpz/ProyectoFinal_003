#version 330 core

// Devuelve los colores en formato RGBA
out vec4 FragColor;


// Recibe el color desde el Vertex Shader
in vec3 color;
// Recibe las coordenadas de textura desde el Vertex Shader
in vec2 texCoord;

// Obtiene la Unidad de Textura desde la función principal (main)
uniform sampler2D tex0;


void main()
{
	FragColor = texture(tex0, texCoord);
}