#include "sg_light_node.h"

SGLightNode::SGLightNode(Light light, std::string nodeName)
	: SGNode(nodeName), light(light)
{
	// TODO
}

void SGLightNode::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	lights.push_back(light);
	SGNode::traverse(parentTransform, models, lights);
}

void SGLightNode::print()
{
	// TODO
}
