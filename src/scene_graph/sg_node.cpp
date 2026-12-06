#include "sg_node.h"

SGNode::SGNode(std::string nodeName)
	: name(nodeName)
{
}

void SGNode::addChild(SGNode *child)
{
	m_children.push_back(child);
}

void SGNode::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	m_parentTransformCache = glm::mat4(parentTransform);
	for (SGNode *child : m_children)
	{
		child->traverse(parentTransform, models, lights);
	}
}

void SGNode::print()
{
	return;
}
SGNode *SGNode::findNodeByName(std::string nodeName)
{
	// std::cout << "Searching for node: " << nodeName << " in node: " << name << std::endl;
	if (name == nodeName)
	{
		return this;
	}
	for (SGNode *child : m_children)
	{
		SGNode *found = child->findNodeByName(nodeName);
		if (found != nullptr)
		{
			return found;
		}
	}
	return nullptr;
}
