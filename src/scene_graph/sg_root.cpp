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
