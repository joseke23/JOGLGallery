#include "sg_node.h"

SGNode::SGNode(std::string nodeName)
	: name(nodeName)
{
	// TODO
}

void SGNode::addChild(SGNode *child)
{
	children.push_back(child);
}

void SGNode::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	for (SGNode *child : children)
	{
		child->traverse(parentTransform, models, lights);
	}
}

void SGNode::print()
{
	// TODO
}
