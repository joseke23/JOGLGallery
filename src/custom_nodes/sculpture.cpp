#include "sculpture.h"

Sculpture::Sculpture(ResourceManager &resourceManager, std::string name)
	: SGNode(name)
{

	// m_children.push_back()
}

void Sculpture::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	// TODO
}

void Sculpture::print()
{
	// TODO
}

void Sculpture::animate(float deltaTime)
{
	// TODO
}
