#ifndef MODEL_H
#define MODEL_H
#include <glm/glm.hpp>
#include <resource_manager.h>
#include <material.h>

class Model
{

public:
    glm::mat4 modelMatrix;
    const Mesh *mesh;
    const Material *material;
    bool transparent;
    Model(const Mesh *mesh, const Material *material, glm::mat4 modelMatrix = glm::mat4(1.0f), bool transparent = false);
    Model(ResourceManager resourceManager, std::string meshName, std::string materialName, glm::mat4 modelMatrix = glm::mat4(1.0f));
};
#endif