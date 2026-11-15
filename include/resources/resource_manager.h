#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include "shader.h"
#include "texture.h"
#include "mesh.h"
#include "material.h"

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
    Mesh createPlaneMesh(float width, float length);

public:
    // Could be more fancy to manage unloading resources
    // Get will create the resource if it doesn't exist, otherwise return the existing one
    const Material *getMaterial(const std::string &materialName);
    const Mesh *getMesh(const std::string &meshName);

    // Should not have to use these
    const Shader *getShader(const std::string &shaderName);
    const Texture *getTexture(const std::string &textureName);
};

#endif