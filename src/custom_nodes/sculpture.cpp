#include "sculpture.h"

Sculpture::Sculpture(ResourceManager &resourceManager, std::string name)
	: SGNode(name)
{
	m_sculptureTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(10.0f, -0.5f, -10.0f)), "Sculpture  Transform");
	m_children.push_back(m_sculptureTransform);
	m_sculptureModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("sculpture"),
											 glm::scale(glm::mat4(1.0f), glm::vec3(2.0f, 3.0f, 2.0f))),
									   "Sculpture Model");
	m_sculptureTransform->addChild(m_sculptureModel);
	m_stalkTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 3.0f, 0.0f)), "Sculpture Stalk Transform");
	m_sculptureTransform->addChild(m_stalkTransform);
	SGModelNode *stalkModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("wood"),
													glm::scale(glm::mat4(1.0f), glm::vec3(0.1f, 1.0f, 0.1f))),
											  "Sculpture Stalk Model");
	m_stalkTransform->addChild(stalkModel);
	m_lightMaterial = new Material(*resourceManager.getMaterial("standard"));
	SGModelNode *lightModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), m_lightMaterial,
													glm::translate(glm::mat4(1.0f), glm::vec3(-0.05f, 1.0f, 0.0f)) * glm::scale(glm::mat4(1.0f), glm::vec3(0.1f, 0.1f, 0.1f))),
											  "Sculpture Base Model");
	m_stalkTransform->addChild(lightModel);
	m_spot = new SGLightNode(Light(glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.0f), LightType::SPOT, glm::vec3(1.0f, -0.007f, -0.0017f), glm::vec3(-1.0f, -1.0f, 0.0f), glm::cos(glm::radians(12.5f)), glm::cos(glm::radians(17.5f))), "Sculpture Spot Light");
	m_stalkTransform->addChild(m_spot);
}

void Sculpture::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	SGNode::traverse(parentTransform, models, lights);
}

void Sculpture::print()
{
	// TODO
}

void Sculpture::animate(float deltaTime)
{
	// TODO
}
