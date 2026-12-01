#include "sg_light_node.h"

SGLightNode::SGLightNode(Light light, std::string nodeName)
	: SGNode(nodeName), light(light)
{
	// TODO
}

void SGLightNode::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	lights.push_back(Light(glm::vec3(parentTransform * glm::vec4(light.position, 1.0f)),
						   light.color, light.type, light.attenuation,
						   glm::vec3(parentTransform * glm::vec4(light.direction, 0.0f)),
						   light.innerConeAngle, light.outerConeAngle));
	SGNode::traverse(parentTransform, models, lights);
}

void SGLightNode::print()
{
	// TODO
}
