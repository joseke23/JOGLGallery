#include "gallery.h"
#include <random>
Gallery::Gallery(ResourceManager &resourceManager, std::string name)
	: SGNode(name)
{
	// Section 1
	m_floor1 = new SGModelNode(Model(resourceManager.getMesh("plane"), resourceManager.getMaterial("woodPlanks"),
									 glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(-10.0f, -5.0f, 0.0f)), glm::vec3(10.0f, 1.0f, 30.0f))),
							   "Floor 1");
	m_leftWall = new SGModelNode(Model(resourceManager.getMesh("cube"), resourceManager.getMaterial("flatColor"),
									   glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(-15.0f, 0.0f, 0.0f)), glm::vec3(1.0f, 10.0f, 30.0f))),
								 "Left Wall");
	m_backWall1 = new SGModelNode(Model(resourceManager.getMesh("cube"), resourceManager.getMaterial("flatColor"),
										glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(-10.0f, 0.0f, -15.0f)), glm::vec3(10.0f, 10.0f, 1.0f))),
								  "Back Wall 1");
	// Section 2
	m_floor2 = new SGModelNode(Model(resourceManager.getMesh("plane"), resourceManager.getMaterial("grassFloor"),
									 glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -5.0f, 0.0f)), glm::vec3(10.0f, 1.0f, 30.0f))),
							   "Floor 2");

	m_backWall2Bot = new SGModelNode(Model(resourceManager.getMesh("cube"), resourceManager.getMaterial("middleBottomWall"),
										   glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -3.5f, -15.0f)), glm::vec3(10.0f, 3.0f, 1.0f))),
									 "Back Wall 2 Bottom");
	m_backWall2Left = new SGModelNode(Model(resourceManager.getMesh("cube"), resourceManager.getMaterial("middleWall"),
											glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(-4.5f, 0.5f, -15.0f)), glm::vec3(1.0f, 5.0f, 1.0f))),
									  "Back Wall 2 Left");
	m_backWall2Right = new SGModelNode(Model(resourceManager.getMesh("cube"), resourceManager.getMaterial("middleWall"),
											 glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(4.5f, 0.5f, -15.0f)), glm::vec3(1.0f, 5.0f, 1.0f))),
									   "Back Wall 2 Right");
	m_backWall2Top = new SGModelNode(Model(resourceManager.getMesh("cube"), resourceManager.getMaterial("middleWall"),
										   glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 4.0f, -15.0f)), glm::vec3(10.0f, 2.0f, 1.0f))),
									 "Back Wall 2 Top");
	m_window = new SGModelNode(Model(resourceManager.getMesh("plane"), resourceManager.getMaterial("window"),
									 glm::scale(
										 glm::rotate(
											 glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.5f, -15.0f)),
											 glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)),
										 glm::vec3(8.0f, 1.0f, 5.0f)),
									 true),
							   "Window");

	Material *billboardMaterial = new Material(*resourceManager.getMaterial("cutout"));
	std::vector<std::string> billboardTextureNamesBig = {
		"treeCutout1",
		"treeCutout2",
		"treeCutout3",
	};
	std::vector<std::string> billboardTextureNamesSmall = {
		"grassSmall",
		"grassSmall2",
	};

	std::string texName;
	glm::mat4 transMat;
	std::mt19937 rng(std::random_device{}());

	std::uniform_real_distribution<float> positionOffset(-4.0f, 4.0f);
	std::uniform_real_distribution<float> rotationDist(-1.0f, 1.0f);
	std::uniform_real_distribution<float> bigScale(6.0f, 7.0f);
	std::uniform_real_distribution<float> smallScale(1.0f, 3.0f);

	std::uniform_int_distribution<int> bigTextureDist(
		0, billboardTextureNamesBig.size() - 1);

	std::uniform_int_distribution<int> smallTextureDist(
		0, billboardTextureNamesSmall.size() - 1);

	SGModelNode *billboard;

	for (int i = 0; i < 6; ++i)
	{
		bool useBigTexture = (std::uniform_int_distribution<int>(0, 1)(rng) == 0);

		texName = useBigTexture
					  ? billboardTextureNamesBig[bigTextureDist(rng)]
					  : billboardTextureNamesSmall[smallTextureDist(rng)];

		billboardMaterial->setUniform("diffuseTex", resourceManager.getTexture(texName));

		float scale = useBigTexture ? bigScale(rng) : smallScale(rng);

		// Random position and rotation
		float x = 0.0f + positionOffset(rng);
		float y = -5.0f + scale / 2.0f;
		float z = 0.0f + positionOffset(rng) * 3;

		float rotation = rotationDist(rng);

		transMat = glm::translate(
			glm::mat4(1.0f),
			glm::vec3(x, y, z));

		transMat = glm::rotate(
			transMat,
			rotation,
			glm::vec3(0.0f, 1.0f, 0.0f));
		transMat = glm::rotate(
			transMat,
			glm::radians(-90.0f),
			glm::vec3(1.0f, 0.0f, 0.0f));

		transMat = glm::scale(
			transMat,
			glm::vec3(scale / 2.0, scale, scale));

		billboard = new SGModelNode(Model(resourceManager.getMesh("plane"), billboardMaterial,
										  transMat, true),
									"Billboard " + std::to_string(i + 1));
		m_billboards.push_back(billboard);
		m_children.push_back(billboard);
		m_billboardMaterials.push_back(billboardMaterial);
		billboardMaterial = new Material(*resourceManager.getMaterial("cutout"));
	}

	// Section 3
	m_floor3 = new SGModelNode(Model(resourceManager.getMesh("plane"), resourceManager.getMaterial("tiles"),
									 glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(10.0f, -5.0f, 0.0f)), glm::vec3(10.0f, 1.0f, 30.0f))),
							   "Floor 3");
	m_rightWall = new SGModelNode(Model(resourceManager.getMesh("cube"), resourceManager.getMaterial("flatColor"),
										glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(15.0f, 0.0f, 0.0f)), glm::vec3(1.0f, 10.0f, 30.0f))),
								  "Right Wall");
	m_backWall3 = new SGModelNode(Model(resourceManager.getMesh("cube"), resourceManager.getMaterial("flatColor"),
										glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(10.0f, 0.0f, -15.0f)), glm::vec3(10.0f, 10.0f, 1.0f))),
								  "Back Wall 3");

	m_children.push_back(m_floor1);
	m_children.push_back(m_leftWall);
	m_children.push_back(m_backWall1);

	m_children.push_back(m_floor2);
	m_children.push_back(m_backWall2Bot);
	m_children.push_back(m_backWall2Top);
	m_children.push_back(m_backWall2Left);
	m_children.push_back(m_backWall2Right);
	m_children.push_back(m_window);

	m_children.push_back(m_floor3);
	m_children.push_back(m_rightWall);
	m_children.push_back(m_backWall3);

	SGTransformNode *phoneTrans = new SGTransformNode(glm::mat4(1.0f), "Phone Transform");
	SGTransformNode *phoneRot = new SGTransformNode(glm::mat4(1.0f), "Phone Rotation");
	m_children.push_back(phoneTrans);
	phoneTrans->addChild(phoneRot);
	// Phone Setup
	phoneRot->addChild(new Phone(resourceManager, "Phone"));
	phoneTrans->translate(glm::vec3(-10.0f, -5.0f, -10.0f));
	phoneRot->rotate(glm::vec3(0.0f, 30.0f, 0.0f));
	phoneTrans->scale(glm::vec3(2.0f));

	// Robot Setup
	m_robot = new Robot(resourceManager, "Robot");
	m_children.push_back(m_robot);
	// Sculpture Setup
	m_sculpture = new Sculpture(resourceManager, "Sculpture");
	m_children.push_back(m_sculpture);
}

void Gallery::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{

	SGNode::traverse(parentTransform, models, lights);
}

void Gallery::print()
{
	SGNode::print();
}
