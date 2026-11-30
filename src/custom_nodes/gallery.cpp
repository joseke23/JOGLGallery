#include "gallery.h"

Gallery::Gallery(ResourceManager &resourceManager, std::string name) : SGNode(name)
{
	m_children.push_back(new Phone(resourceManager, "Phone"));
}

void Gallery::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	SGNode::traverse(parentTransform, models, lights);
}

void Gallery::print()
{
	SGNode::print();
}
