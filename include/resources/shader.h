#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <glad/glad.h>
#include <variant>
#include <glm/glm.hpp>
#include <texture.h>
using UniformValue = std::variant<int, float, glm::vec2, glm::vec3, glm::vec4, glm::mat4, Texture *>;

class Shader
{
private:
    unsigned int m_id;

    bool compileShader(unsigned int shader, const std::string &source);

public:
    Shader(std::string vertexShader, std::string fragmentShader);
    ~Shader();

    unsigned int getId();

    // Eventually write some stuff to help with uniform handling
};
#endif