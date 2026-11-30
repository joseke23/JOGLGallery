#ifndef MATERIAL_H
#define MATERIAL_H

#include <string>
#include <map>
#include "shader.h"

class Material
{
    friend class Renderer;

public:
    Material(const Shader *shader, const std::map<std::string, UniformValue> &uniformBindings = {});
    const Shader *getShader() const;
    const std::map<std::string, UniformValue> &getUniformBindings() const;
    void setUniform(const std::string &name, const UniformValue &value);

protected:
    const Shader *m_shader;
    std::map<std::string, UniformValue> m_uniformBindings;
    void use(int &textureUnit) const;
};

#endif