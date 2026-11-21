#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <glad/glad.h>
#include <variant>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <texture.h>
#include <iostream>
#include <unordered_set>
using UniformValue = std::variant<int, float, glm::vec2, glm::vec3, glm::vec4, glm::mat4, const Texture *>;

enum class ShaderType
{
    Vertex,
    Fragment,
    Program
};

std::string typeName(UniformValue type);
class Shader
{
private:
    unsigned int m_programId;

    bool logErrors(unsigned int shader, ShaderType type);
    mutable std::unordered_set<std::string> m_cachedUniforms; // Cache for uniform locations

public:
    Shader(std::string vertexShader, std::string fragmentShader);
    ~Shader();

    Shader(const Shader &) = delete;
    Shader &operator=(const Shader &) = delete;
    Shader(Shader &&o) noexcept;
    Shader &operator=(Shader &&o) noexcept;

    void use() const;
    void setUniform(const std::string &name, UniformValue value, int &textureUnit) const;
};
#endif

// Texture unit should be a mutable member function but i found out too late and it works