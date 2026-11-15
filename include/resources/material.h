#ifndef MATERIAL_H
#define MATERIAL_H
#include <resource_manager.h>

#include <string>
#include <map>

class Material
{
    friend class Renderer;

public:
    Material(const Shader *shader, const std::map<std::string, UniformValue> &uniformBindings = {});
    const Shader *getShader() const;
    const std::map<std::string, UniformValue> &getUniformBindings() const;

protected:
    const Shader *m_shader;
    std::map<std::string, UniformValue> m_uniformBindings;
    void use() const;
};

#endif