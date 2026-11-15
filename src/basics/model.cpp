#include "model.h"

Model::Model(const Mesh *mesh, const Material *material, glm::mat4 modelMatrix = glm::mat4(1.0f))
	: mesh(mesh), material(material), modelMatrix(modelMatrix) {};

Model::Model(ResourceManager resourceManager, std::string meshName, std::string materialName, glm::mat4 modelMatrix = glm::mat4(1.0f))
	: modelMatrix(modelMatrix)
{
	this->mesh = resourceManager.getMesh(meshName);
	this->material = resourceManager.getMaterial(materialName);
}
