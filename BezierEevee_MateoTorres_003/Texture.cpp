#include"Texture.h"

Texture::Texture(const char* image, GLenum texType, GLenum slot, GLenum format, GLenum pixelType)
{
	// Asigna el tipo de textura al objeto de textura
	type = texType;

	// Almacena el ancho, alto y el número de canales de color de la imagen
	int widthImg, heightImg, numColCh;
	// Invierte la imagen verticalmente para que aparezca al derecho
	stbi_set_flip_vertically_on_load(true);
	// Lee la imagen desde un archivo y la almacena en bytes
	unsigned char* bytes = stbi_load(image, &widthImg, &heightImg, &numColCh, 0);

	// Genera un objeto de textura de OpenGL
	glGenTextures(1, &ID);
	// Asigna la textura a una Unidad de Textura
	glActiveTexture(slot);
	glBindTexture(texType, ID);

	// Configura el tipo de algoritmo que se utiliza para hacer la imagen más pequeña o más grande
	glTexParameteri(texType, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_LINEAR);
	glTexParameteri(texType, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Configura la forma en que la textura se repite (si es que se repite)
	glTexParameteri(texType, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(texType, GL_TEXTURE_WRAP_T, GL_REPEAT);

	// Líneas extra en caso de que elijas usar GL_CLAMP_TO_BORDER
	// float flatColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
	// glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, flatColor);

	// Asigna la imagen al objeto de Textura de OpenGL
	glTexImage2D(texType, 0, GL_RGBA, widthImg, heightImg, 0, format, pixelType, bytes);
	// Genera MipMaps
	glGenerateMipmap(texType);

	// Elimina los datos de la imagen ya que ahora están en el objeto de Textura de OpenGL
	stbi_image_free(bytes);

	// Desenlaza el objeto de Textura de OpenGL para que no pueda modificarse accidentalmente
	glBindTexture(texType, 0);
}

void Texture::texUnit(Shader& shader, const char* uniform, GLuint unit)
{
	// Obtiene la ubicación de la variable uniform
	GLuint texUni = glGetUniformLocation(shader.ID, uniform);
	// El Shader debe estar activado antes de cambiar el valor de un uniform
	shader.Activate();
	// Establece el valor del uniform
	glUniform1i(texUni, unit);
}

void Texture::Bind()
{
	glBindTexture(type, ID);
}

void Texture::Unbind()
{
	glBindTexture(type, 0);
}

void Texture::Delete()
{
	glDeleteTextures(1, &ID);
}