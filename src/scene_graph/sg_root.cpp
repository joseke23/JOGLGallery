#include "sg_root.h"
SGRoot::SGRoot(SGNode *rootNode)
	: root(rootNode)
{
}
void SGRoot::traverse()
{
	models.clear();
	lights.clear();
	root->traverse(glm::mat4(1.0f), models, lights);
}
