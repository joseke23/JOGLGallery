#ifndef MODEL_H
#define MODEL_H
#include <glm/glm.hpp>
#include <resource_manager.h>
#include <material.h>

class Model
{

public:
    glm::mat4 modelMatrix;
    Mesh *mesh;
    Material *material;
    Model(Mesh *mesh, Material *material, glm::mat4 modelMatrix = glm::mat4(1.0f));
    Model(ResourceManager resourceManager, std::string meshName, std::string materialName, glm::mat4 modelMatrix = glm::mat4(1.0f));
};
#endif