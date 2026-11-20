#include "shader.h"
std::string typeName(UniformValue type)
{
	return std::visit([](auto &&arg) -> std::string
					  {
		using T = std::decay_t<decltype(arg)>;
		if constexpr (std::is_same_v<T, int>)
		{
			return "int";
		}
		else if constexpr (std::is_same_v<T, float>)
		{
			return "float";
		}
		else if constexpr (std::is_same_v<T, glm::vec2>)
		{
			return "vec2";
		}
		else if constexpr (std::is_same_v<T, glm::vec3>)
		{
			return "vec3";
		}
		else if constexpr (std::is_same_v<T, glm::vec4>)
		{
			return "vec4";
		}
		else if constexpr (std::is_same_v<T, glm::mat4>)
		{
			return "mat4";
		}
		else if constexpr (std::is_same_v<T, const Texture*>)
		{
			return "texture";
		}
		else
		{
			return "unknown";
		} }, type);
}

bool Shader::logErrors(unsigned int shader, ShaderType type)
{
	int success;
	char infoLog[1024];
	switch (type)
	{
	case ShaderType::Vertex:
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (success == GL_FALSE)
		{
			glGetShaderInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n"
					  << infoLog << "\n------------------------------------\n";
			return false;
		}
		break;
	case ShaderType::Fragment:
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (success == GL_FALSE)
		{
			glGetShaderInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n"
					  << infoLog << "\n------------------------------------\n";
			return false;
		}
		break;
	case ShaderType::Program:
		glGetProgramiv(shader, GL_LINK_STATUS, &success);
		if (success == GL_FALSE)
		{
			glGetProgramInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n"
					  << infoLog << "\n------------------------------------\n";
			return false;
		}
		break;
	default:
		break;
	}
	return true;
}

Shader::Shader(std::string vertexShader, std::string fragmentShader)
{
	unsigned int vertexId = glCreateShader(GL_VERTEX_SHADER);
	const char *vertexSource = vertexShader.c_str();
	glShaderSource(vertexId, 1, &vertexSource, NULL);
	glCompileShader(vertexId);
	/*if (!logErrors(vertexId, ShaderType::Vertex))
	{
		std::cout << vertexShader << "\n------------------------------------\n\n\n";
	}/**/

	unsigned int fragmentId = glCreateShader(GL_FRAGMENT_SHADER);
	const char *fragmentSource = fragmentShader.c_str();
	glShaderSource(fragmentId, 1, &fragmentSource, NULL);
	glCompileShader(fragmentId);
	/*if (!logErrors(fragmentId, ShaderType::Fragment))
	{
		std::cout << fragmentShader << "\n------------------------------------\n\n\n";
	}/**/

	m_programId = glCreateProgram();
	glAttachShader(m_programId, vertexId);
	glAttachShader(m_programId, fragmentId);
	glLinkProgram(m_programId);
	/*if (!logErrors(m_programId, ShaderType::Program))
	{
		std::cout << "Vertex Shader:\n"
				  << vertexShader << "\n------------------------------------\n"
				  << "Fragment Shader:\n"
				  << fragmentShader << "\n------------------------------------\n\n\n";
	}/**/
	glDeleteShader(vertexId);
	glDeleteShader(fragmentId);
}

Shader::~Shader()
{

	glDeleteProgram(m_programId);
}

void Shader::use() const
{
	// std::cout << "Using shader program: " << m_programId << std::endl;
	glUseProgram(m_programId);
}
// Slightly effed i know
void Shader::setUniform(const std::string &name, UniformValue value, int &textureUnit) const
{
	GLint location = glGetUniformLocation(m_programId, name.c_str());
	if (location == -1)
	{
		std::cout << "Uniform " << name << " not found\n";
		return;
	}

	std::visit([location, &textureUnit](auto &&arg)
			   {
		using T = std::decay_t<decltype(arg)>;
		if constexpr (std::is_same_v<T, int>)
		{
			glUniform1i(location, arg);
		}
		else if constexpr (std::is_same_v<T, float>)
		{
			glUniform1f(location, arg);
		}
		else if constexpr (std::is_same_v<T, glm::vec2>)
		{
			glUniform2f(location, arg.x, arg.y);
		}
		else if constexpr (std::is_same_v<T, glm::vec3>)
		{
			glUniform3f(location, arg.x, arg.y, arg.z);
		}
		else if constexpr (std::is_same_v<T, glm::vec4>)
		{
			glUniform4f(location, arg.x, arg.y, arg.z, arg.w);
		}
		else if constexpr (std::is_same_v<T, glm::mat4>)
        {
            glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(arg));
        }
        else if constexpr (std::is_same_v<T, const Texture*>)
        {
			//std::cout << "Binding texture to unit " << textureUnit << std::endl;
            const Texture* texture = arg;
			texture->bindToUnit(textureUnit);
			glUniform1i(location, textureUnit);
			textureUnit++;
        } }, value);
}

Shader::Shader(Shader &&o) noexcept
	: m_programId(o.m_programId)
{
	o.m_programId = 0;
}