#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include "shader.h"
#include "texture.h"
#include "mesh.h"

#include <string>
#include <map>

class ResourceManager
{
private:
    std::map<std::string, Shader> m_shaders;
    std::map<std::string, Texture> m_textures;
    std::map<std::string, Mesh> m_meshes;

    // Shaders and textures from files
    Shader loadShader(const std::string &shaderFilename);
    Texture loadTexture(const std::string &textureFilename);

    // Meshes from procedural generation
    Mesh createSphereMesh(float radius, int sectorCount, int stackCount);
    Mesh createCubeMesh(float size);

public:
    static Shader getShader(const std::string &shaderName);
    static Texture getTexture(const std::string &textureName);
    static Mesh getMesh(const std::string &meshName);
};

#endif