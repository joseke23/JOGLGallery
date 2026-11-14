#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include "shader.h"
#include "texture.h"
#include "mesh.h"

#include <string>

class ResourceManager
{
public:
    static Shader getShader(const std::string &shaderName);
    static Texture getTexture(const std::string &textureName);
    static Mesh getMesh(const std::string &meshName);
};

#endif