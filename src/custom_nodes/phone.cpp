#include "phone.h"

Phone::Phone(ResourceManager &resourceManager, std::string name)
	: m_phoneModel(resourceManager.getMesh("cube"), resourceManager.getMaterial("phoneOff")),
	  m_baseModel(resourceManager.getMesh("cube"), resourceManager.getMaterial("lightingTest")),
	  m_phoneMaterial(new Material(*resourceManager.getMaterial("phoneOff"))),
	  m_offMaterial(resourceManager.getMaterial("phoneOff")),
	  m_animationTime(0.0f),
	  isOn(false),
	  SGNode(name)
{
	m_onTextures.push_back(resourceManager.getTexture("cat"));
	m_onTextures.push_back(resourceManager.getTexture("white"));
	m_baseModel.modelMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.7f, 0.0f)) * glm::scale(glm::mat4(1.0f), glm::vec3(1.2f, 0.2f, 1.2f));
	m_phoneModel.modelMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 1.4f, 0.0f)) * glm::scale(glm::mat4(1.0f), glm::vec3(0.9f, 1.8f, 0.1f));
}

void Phone::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	Model phoneModel(m_phoneModel.mesh, m_phoneModel.material, parentTransform * m_phoneModel.modelMatrix);
	Model baseModel(m_baseModel.mesh, m_baseModel.material, parentTransform * m_baseModel.modelMatrix);
	models.push_back(phoneModel);
	models.push_back(baseModel);
	SGNode::traverse(parentTransform, models, lights);
}

void Phone::animate(float deltaTime)
{
	if (isOn)
	{
		m_animationTime += deltaTime;
		if (m_animationTime > 1.0f)
		{
			m_animationTime = 0.0f;
		}

		m_phoneMaterial->setUniform("emmissiveTex", m_onTextures[static_cast<int>(m_animationTime * m_onTextures.size())]);
		m_phoneModel.material = m_phoneMaterial;
	}
	else
	{
		m_phoneModel.material = m_offMaterial;
		m_animationTime = 0.0f;
	}
}

void Phone::print()
{
	std::cout << "I am a PHOnE named: " << name << std::endl;
	return;
}
