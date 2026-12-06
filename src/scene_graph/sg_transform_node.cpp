#include "sg_transform_node.h"

SGTransformNode::SGTransformNode(glm::mat4 transform, std::string nodeName)
	: transform(transform),
	  SGNode(nodeName)
{
	// TODO
}

void SGTransformNode::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	SGNode::traverse(parentTransform * transform, models, lights);
}

void SGTransformNode::translate(glm::vec3 translation)
{
	transform = glm::translate(transform, translation);
}

void SGTransformNode::scale(glm::vec3 scale)
{
	transform = glm::scale(transform, scale);
}

void SGTransformNode::rotate(glm::vec3 eulerAngles)
{
	transform = glm::rotate(transform, glm::radians(eulerAngles.x), glm::vec3(1.0f, 0.0f, 0.0f));
	transform = glm::rotate(transform, glm::radians(eulerAngles.y), glm::vec3(0.0f, 1.0f, 0.0f));
	transform = glm::rotate(transform, glm::radians(eulerAngles.z), glm::vec3(0.0f, 0.0f, 1.0f));
}

glm::vec3 SGTransformNode::getPosition() const
{
	return glm::vec3((transform * m_parentTransformCache)[3]);
}