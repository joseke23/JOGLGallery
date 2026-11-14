#ifndef MATERIAL_H
#define MATERIAL_H
#include <resource_manager.h>

#include <string>
#include <map>

class Material
{
public:
    Shader *shader;
    std::map<std::string, UniformValue> uniformBindings;
    Material();
};

#endif