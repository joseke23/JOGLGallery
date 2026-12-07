#include "dog.h"

Dog::Dog(ResourceManager &resourceManager, std::string name)
{
	m_dogModel = new SGModelNode(Model(resourceManager.getMesh("plane"), resourceManager.getMaterial("dog"),
									   glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -69.0f, -2.0f)), true),
								 "Dog Model");
	SGTransformNode *dogTransform = new SGTransformNode(glm::scale(glm::rotate(glm::rotate(glm::mat4(1.0f), glm::radians(180.0f), glm::vec3(0.0f, 0.0f, 1.0f)), glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)), glm::vec3(1.0f)), "Dog Transform");
	dogTransform->addChild(m_dogModel);
	m_children.push_back(dogTransform);
}

void Dog::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	SGNode::traverse(parentTransform, models, lights);
}

void Dog::print()
{
	// TODO
}

void Dog::animate(float deltaTime, float currentTime)
{
	m_dogModel->model.modelMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(std::sin(currentTime / 10) * 50.0f, -69.0f, -2.0f + std::pow(std::cos(currentTime * 5), 2.0f) * 0.5f));
}
