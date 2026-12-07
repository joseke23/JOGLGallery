#include "model.h"

Model::Model(const Mesh *mesh, const Material *material, glm::mat4 modelMatrix, bool transparent)
	: mesh(mesh), material(material), modelMatrix(modelMatrix), transparent(transparent) {};

Model::Model(ResourceManager resourceManager, std::string meshName, std::string materialName, glm::mat4 modelMatrix)
	: modelMatrix(modelMatrix)
{
	this->mesh = resourceManager.getMesh(meshName);
	this->material = resourceManager.getMaterial(materialName);
}
