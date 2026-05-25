#include"shaderClass.h"

// Lee un archivo de texto y devuelve una cadena con todo el contenido del archivo
std::string get_file_contents(const char* filename)
{
	std::ifstream in(filename, std::ios::binary);
	if (in)
	{
		std::string contents;
		in.seekg(0, std::ios::end);
		contents.resize(in.tellg());
		in.seekg(0, std::ios::beg);
		in.read(&contents[0], contents.size());
		in.close();
		return(contents);
	}
	throw(errno);
}

// Constructor que construye el Programa de Shader a partir de 2 shaders diferentes
Shader::Shader(const char* vertexFile, const char* fragmentFile)
{
	// Lee vertexFile y fragmentFile y almacena las cadenas de texto
	std::string vertexCode = get_file_contents(vertexFile);
	std::string fragmentCode = get_file_contents(fragmentFile);

	// Convierte las cadenas de texto de los recursos del shader en arreglos de caracteres
	const char* vertexSource = vertexCode.c_str();
	const char* fragmentSource = fragmentCode.c_str();

	// Crea el Objeto Vertex Shader y obtiene su referencia
	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	// Adjunta el código fuente del Vertex Shader al Objeto Vertex Shader
	glShaderSource(vertexShader, 1, &vertexSource, NULL);
	// Compila el Vertex Shader en código máquina
	glCompileShader(vertexShader);
	// Verifica si el Shader se compiló correctamente
	compileErrors(vertexShader, "VERTEX");

	// Crea el Objeto Fragment Shader y obtiene su referencia
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	// Adjunta el código fuente del Fragment Shader al Objeto Fragment Shader
	glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
	// Compila el Fragment Shader en código máquina
	glCompileShader(fragmentShader);
	// Verifica si el Shader se compiló correctamente
	compileErrors(fragmentShader, "FRAGMENT");

	// Crea el Objeto Programa de Shader y obtiene su referencia
	ID = glCreateProgram();
	// Adjunta los Vertex y Fragment Shaders al Programa de Shader
	glAttachShader(ID, vertexShader);
	glAttachShader(ID, fragmentShader);
	// Concluye/Enlaza todos los shaders juntos en el Programa de Shader
	glLinkProgram(ID);
	// Verifica si los Shaders se enlazaron correctamente
	compileErrors(ID, "PROGRAM");

	// Elimina los objetos Vertex y Fragment Shader que ahora son inútiles
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

}

// Activa el Programa de Shader
void Shader::Activate()
{
	glUseProgram(ID);
}

// Elimina el Programa de Shader
void Shader::Delete()
{
	glDeleteProgram(ID);
}

// Verifica si los diferentes Shaders se han compilado correctamente
void Shader::compileErrors(unsigned int shader, const char* type)
{
	// Almacena el estado de la compilación
	GLint hasCompiled;
	// Arreglo de caracteres para almacenar el mensaje de error
	char infoLog[1024];
	if (type != "PROGRAM")
	{
		glGetShaderiv(shader, GL_COMPILE_STATUS, &hasCompiled);
		if (hasCompiled == GL_FALSE)
		{
			glGetShaderInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "SHADER_COMPILATION_ERROR for:" << type << "\n" << infoLog << std::endl;
		}
	}
	else
	{
		glGetProgramiv(shader, GL_LINK_STATUS, &hasCompiled);
		if (hasCompiled == GL_FALSE)
		{
			glGetProgramInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "SHADER_LINKING_ERROR for:" << type << "\n" << infoLog << std::endl;
		}
	}
}