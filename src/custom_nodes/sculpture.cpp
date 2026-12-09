#include "sculpture.h"

Sculpture::Sculpture(ResourceManager &resourceManager, std::string name)
	: SGNode(name)
{

	m_sculptureMaterial = new Material(*resourceManager.getMaterial("wood3D"));
	m_sculpturePosTransform = new SGTransformNode(glm::mat4(1.0f), "Sculpture Position Transform");
	SGTransformNode *sculptureTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(10.0f, -0.5f, -10.0f)), "Sculpture  Transform");
	m_sculptureRotationTransform = new SGTransformNode(glm::rotate(glm::mat4(1.0f), glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f)), "Sculpture Rotation Transform");

	m_children.push_back(m_sculpturePosTransform);
	m_sculptureModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), m_sculptureMaterial,
											 glm::scale(glm::mat4(1.0f), glm::vec3(2.0f, 3.0f, 2.0f))),
									   "Sculpture Model");
	m_sculpturePosTransform->addChild(sculptureTransform);
	sculptureTransform->addChild(m_sculptureRotationTransform);
	m_sculptureRotationTransform->addChild(m_sculptureModel);
	// CHECKPOINT
	m_stalkTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 3.0f, 0.0f)), "Sculpture Stalk Transform");
	sculptureTransform->addChild(m_stalkTransform);
	SGModelNode *stalkModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), m_sculptureMaterial,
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

	m_faceTextures.push_back(resourceManager.getTexture("faceFem"));
}

void Sculpture::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	SGNode::traverse(parentTransform, models, lights);
}

void Sculpture::print()
{
	// TODO
}

void Sculpture::animate(float deltaTime, float currentTime)
{
	m_animationTime += deltaTime;
	m_sculptureMaterial->setUniform("time", m_animationTime);
	m_sculptureMaterial->setUniform("noiseOverlayTex", m_faceTextures[0]);
	m_sculptureRotationTransform->transform = glm::rotate(glm::mat4(1.0f), std::sin(m_animationTime * 0.5f) * 0.5f + 1.0f, glm::vec3(0.0f, 1.0f, 0.0f));
	m_sculpturePosTransform->transform = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, std::sin(m_animationTime * 1.0f) * 1.0f, 0.0f));
	// std::cout << "Sculpture Animation Time: " << m_animationTime << std::endl;
}
