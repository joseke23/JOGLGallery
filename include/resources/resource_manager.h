#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include "shader.h"
#include "texture.h"
#include "mesh.h"
#include "material.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <iostream>
#include <map>
#include <stb/stb_image.h>
#include <regex>

#include <glm/gtc/constants.hpp>

namespace fs = std::filesystem;
/*
 * ResourceManager class is responsible for loading and managing resources such as shaders, textures, meshes, and materials.
 * It performs all filesystem operations to load resources from the specified asset path.
 * Meshes are createdprocedurally,
 * It currently expects that the asset path has the following structure:
 * assets/
 * ├── shaders/
 * │   ├── vertex/
 * │   └── fragment/
 * ├── textures/
 * └── materials/
 * Materials use a text format that specifies the shader and uniform bindings. The format is as follows:
 * shader: <shader_name>
 * <uniform_name>: <uniform_value>
 *
 * Uniform values are automatically interpreted into a type depending on the presence of a decimal point or number of values.
 * Textures are listed thorough their string name and must be enclosed with ""
 */
class ResourceManager
{
private:
    std::map<std::string, Shader> m_shaders;
    std::map<std::string, Texture> m_textures;
    std::map<std::string, Mesh> m_meshes;
    std::map<std::string, Material> m_materials;

    // Meshes from procedural generation
    Mesh createSphereMesh(float radius, int sectorCount, int stackCount);
    Mesh createCubeMesh(float size);
    Mesh createPlaneMesh(float width, float length);

    // Could be array
    fs::path m_shaderPath;
    fs::path m_vertexShaderPath;
    fs::path m_fragmentShaderPath;
    fs::path m_texturePath;
    fs::path m_materialPath;

public:
    // Could have more overloads for more complex resource path
    ResourceManager(std::string assetPath = "assets/");
    // Could be more fancy to manage unloading resources
    // Get will create the resource if it doesn't exist, otherwise return the existing one
    const Material *getMaterial(const std::string &materialName);
    const Mesh *getMesh(const std::string &meshName);

    // Should not really have to use these outside the class
    const Shader *getShader(const std::string &shaderName);
    // Add default black and white texture
    const Texture *getTexture(const std::string &textureName);
};

#endif