#include "gallery.h"

Gallery::Gallery(ResourceManager &resourceManager, std::string name)
	: SGNode(name), m_backWall1(resourceManager.getMesh("cube"), resourceManager.getMaterial("lightingTest")),
	  m_backWall3(resourceManager.getMesh("cube"), resourceManager.getMaterial("lightingTest")),
	  m_leftWall(resourceManager.getMesh("cube"), resourceManager.getMaterial("lightingTest")),
	  m_rightWall(resourceManager.getMesh("cube"), resourceManager.getMaterial("lightingTest")),
	  m_floor1(resourceManager.getMesh("plane"), resourceManager.getMaterial("lightingTest")),
	  m_floor2(resourceManager.getMesh("plane"), resourceManager.getMaterial("lightingTest")),
	  m_floor3(resourceManager.getMesh("plane"), resourceManager.getMaterial("lightingTest"))
{

	SGTransformNode *phoneTrans = new SGTransformNode(glm::mat4(1.0f), "Phone Transform");
	m_children.push_back(phoneTrans);
	phoneTrans->addChild(new Phone(resourceManager, "Phone"));
	phoneTrans->translate(glm::vec3(0.0f, 0.0f, -5.0f));
}

void Gallery::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{
	SGNode::traverse(parentTransform, models, lights);
}

void Gallery::print()
{
	SGNode::print();
}
