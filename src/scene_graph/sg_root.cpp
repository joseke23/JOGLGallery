#include "sg_root.h"
SGRoot::SGRoot(SGNode *rootNode)
	: rootNode(rootNode)
{
	if (rootNode == nullptr)
	{
		rootNode = new SGNode("Root Node");
	}
}
void SGRoot::traverse()
{
	models.clear();
	lights.clear();
	rootNode->traverse(glm::mat4(1.0f), models, lights);
}

SGNode *SGRoot::findNodeByName(std::string nodeName)
{

	SGNode *found = rootNode->findNodeByName(nodeName);
	if (found != nullptr)
	{
		return found;
	}
	std::cerr << "Node " << nodeName << " not found." << std::endl;
	return nullptr;
}