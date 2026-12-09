#include "robot.h"

extern const float ROBOT_SIZE;
extern const float ROBOT_HEAD_SIZE;
// Foot size is always 1
extern const float ROBOT_BODY_SIZE;

extern const float ROBOT_EYE_SIZE;
extern const float ROBOT_ANTENNA_SIZE;

const float MAX_SPEED = 100.0f;
const float ACCEL_CONST = 20.5f;
const float BRAKE_CONST = 50.0f;
Robot::Robot(ResourceManager &resourceManager, std::string name)
	: SGNode(name), m_velocity(0.0f), m_targetPosition(256.0f, 256.0f),
	  m_rollAnimation(0.0f), m_animationTime(0.0f), m_state(RobotState::neutral),
	  m_targetBodyRotation(0.0f), m_currentBodyRotation(0.0f)
{
	std::cout << "Creating Robot Node" << std::endl;
	// Robot Position and Scale
	m_robotPosTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(-10.0f, -4.5f, 10.0f)), "Robot Transform");
	m_robotScaleTransform = new SGTransformNode(glm::scale(glm::mat4(1.0f), glm::vec3(ROBOT_SIZE)), "Robot Scale Transform");
	m_robotPosTransform->addChild(m_robotScaleTransform);
	m_children.push_back(m_robotPosTransform);
	// Foot
	m_footPosTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.5f, 0.0f)), "Robot Body Transform");
	m_footModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("robotFoot"),
										glm::mat4(1.0f)),
								  "Robot Foot");
	m_robotScaleTransform->addChild(m_footPosTransform);
	m_footPosTransform->addChild(m_footModel);
	// Body
	m_bodyPosTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f)), "Robot Body Transform");
	m_bodyRotTransform = new SGTransformNode(glm::mat4(1.0f), "Robot Body Transform"); // Unneeded but might be useful
	m_bodyModel = new SGModelNode(Model(resourceManager.getMesh("sphere"), resourceManager.getMaterial("robotBody"),
										glm::translate(glm::scale(glm::mat4(1.0f), glm::vec3(0.9f, ROBOT_BODY_SIZE, 0.9f)), glm::vec3(0.0f, 1.0f, 0.0f))),
								  "Robot Body");
	m_footPosTransform->addChild(m_bodyRotTransform);
	m_bodyRotTransform->addChild(m_bodyPosTransform);
	m_bodyPosTransform->addChild(m_bodyModel);

	m_headPosTransform = new SGTransformNode(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f)), "Robot Head Transform");
	m_head = new RobotHead(resourceManager, "Robot Head");
	m_bodyModel->addChild(m_headPosTransform);
	m_headPosTransform->addChild(m_head);

	std::cout << "Robot Node Created" << std::endl;
}

void Robot::traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights)
{

	SGNode::traverse(parentTransform, models, lights);
}

void Robot::animate(float deltaTime, float currentTime)
{
	// m_bodyRotTransform->transform = glm::rotate(glm::mat4(1.0f), glm::radians(30.0f), glm::vec3(-m_velocity.x, 1.0f, -m_velocity.y));
	// m_velocity = glm::vec2(std::sin(currentTime) * 100, std::cos(currentTime) * 100);

	m_animateBody(deltaTime, currentTime);
	m_animateMovement(deltaTime, currentTime);
	m_animateScale();
	m_head->animate(deltaTime, currentTime);
	m_animationTime += deltaTime;
	// std::cout << "Robot Animation Time: " << m_animationTime << std::endl;
}

// Imagine if PID control was just I control...
void Robot::m_animateMovement(float deltaTime, float currentTime)
{
	deltaTime = glm::min(deltaTime, 0.05f);
	if (m_targetPosition == glm::vec2(256.0f, 256.0f))
	{
		return;
	}
	glm::vec2 error = m_targetPosition - glm::vec2(getPosition().x, getPosition().z);
	float dist = glm::length(error);

	// std::cout << "Robot error: " << glm::length(error) << std::endl;

	glm::vec2 desiredVel(0.0f);
	if (dist < 1e-5f)
	{
		m_targetPosition = glm::vec2(256.0f, 256.0f);
		m_velocity = glm::vec2(0.0f);
		return;
	}

	float speed = glm::min(glm::sqrt(BRAKE_CONST * dist), MAX_SPEED);
	desiredVel = (error / dist) * speed;
	// Move velocity toward desiredVel, limited by ACCEL or BRAKE
	glm::vec2 dv = desiredVel - m_velocity;
	float maxChange = (glm::length(desiredVel) < glm::length(m_velocity) ? BRAKE_CONST : ACCEL_CONST) * deltaTime;
	if (glm::length(dv) > maxChange)
		dv = glm::normalize(dv) * maxChange;
	m_velocity += dv;

	m_animateRoll(deltaTime, m_velocity);
	m_robotPosTransform->translate(glm::vec3(m_velocity.x, 0.0f, m_velocity.y) * deltaTime);
}
void Robot::print()
{
	// TODO
}

glm::vec3 Robot::getPosition() const
{
	return m_robotPosTransform->getPosition();
}
void Robot::m_animateRoll(float deltaTime, glm::vec2 direction)
{
	if (glm::length(m_velocity) < 1e-6f)
	{
		return;
	}
	// std::cout << "Rolling Robot in direction: " << direction.x << ", " << direction.y << std::endl;
	glm::vec3 velocity = glm::vec3(direction.x, 0.0f, direction.y);
	glm::vec3 axis = glm::normalize(glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), velocity));
	float angle = glm::length(velocity) * deltaTime;

	m_footModel->model.modelMatrix = glm::rotate(m_footModel->model.modelMatrix, angle, axis);
}
void Robot::m_reactPhone(float deltaTime, float currentTime)
{
	if (m_animationTime > 9.0f)
	{
		m_animationTime = 0.0f;
		m_state = RobotState::neutral;
	}
	if (m_animationTime < 5.0f) // Wind up
	{
		m_head->setChitterSpeed(m_animationTime / 5.0f * 6.0f + 2.0f);
		m_head->setHeadPercentage(m_animationTime / 5.0f);
		m_head->setHeadColor(glm::vec3(1.0f, 0.0f, 0.0f));
		m_robotHeight = 1.0f + std::sin(m_animationTime / 5.0f * glm::two_pi<float>() * 3.25f) * (m_animationTime / 5.0f) * 0.3f;
		// m_robotWidth = 1.0f + std::sin(m_animationTime / 2.5f * glm::two_pi<float>()) * (m_animationTime / 2.5f);
	}
	else if (m_animationTime < 6.0f) // Reaction
	{
		float scaledTime = (m_animationTime - 5.0f) / 1.0f;
		m_head->setChitterSpeed(0.0f);
		m_head->setAntennaTranslation(std::sin(scaledTime * glm::pi<float>()) * 0.5f);
		m_setBodyTranslate(std::sin(scaledTime * glm::pi<float>()));
		m_setHeadTranslate(std::sin(scaledTime * glm::pi<float>()));
	}
	else if (m_animationTime < 8.0f) // Wind down
	{
		float scaledTime = (m_animationTime - 6.0f) / 2.0f;
		m_robotHeight = 1.3f - scaledTime * 0.3f;
		m_head->setHeadPercentage(1.0f - scaledTime);
	}
	return;
}
void Robot::m_reactWindow(float deltaTime, float currentTime)
{
	if (m_animationTime > 7.0f)
	{
		m_animationTime = 0.0f;
		m_state = RobotState::neutral;
	}
	if (m_animationTime < 6.0f)
	{

		m_head->setChitterSpeed(0.0f);
		m_head->setMandibleRotation(glm::vec3((1 - std::pow(std::cos(m_animationTime / 6.0f * glm::pi<float>()), 4.0f)) * glm::radians(60.0f), 0.0f, 0.0f));
		m_robotHeight = 1.0f - std::sin(m_animationTime / 6.0f * glm::pi<float>()) * (m_animationTime / 6.0f) * 0.3f;
	}
	return;
}
void Robot::m_reactSculpture(float deltaTime, float currentTime)
{
	if (m_animationTime > 6.0f)
	{
		m_head->setHeadPercentage(0.0f);
		m_head->setHeadColor(glm::vec3(0.0f, 0.0f, 0.0f));
		m_animationTime = 0.0f;
		m_state = RobotState::neutral;
	}
	if (m_animationTime < 5.0f) // Wind up
	{
		float scaledTime = m_animationTime / 5.0f;
		m_head->setChitterSpeed(std::sin(m_animationTime / 5.0f * glm::pi<float>()) * 8.0f);
		m_head->setHeadPercentage(scaledTime);
		m_head->setHeadColor(glm::vec3(0.0f, 0.0f, 0.1f));
	}
	if (m_animationTime < 6.0f) // Wind down
	{
		float scaledTime = (m_animationTime - 5.0f) / 1.0f;
		m_head->setChitterSpeed(2.0f);
		m_head->setHeadPercentage(1 - scaledTime);
	}

	return;
}
void Robot::m_pause(float deltaTime, float currentTime)
{
	if (m_animationTime > 3.0f)
	{
		m_animationTime = 0.0f;
		m_state = RobotState::neutral;
	}
	return;
}

int Robot::goTo(glm::vec2 position)
{

	m_targetPosition = position;
	return 0;
}
int Robot::setState(RobotState state)
{
	if (m_state != RobotState::neutral)
	{
		return 1;
	}
	m_state = state;
	m_animationTime = 0.0f;
	return 0;
}
void Robot::m_animateBody(float deltaTime, float currentTime)
{
	// Fix body rotation to be shortest
	float rotationDifference = std::fmod((m_targetBodyRotation - m_currentBodyRotation) + glm::pi<float>(), glm::two_pi<float>());
	if (rotationDifference < 0.0f)
	{
		rotationDifference += glm::two_pi<float>();
	}
	rotationDifference -= glm::pi<float>();
	if (std::abs(rotationDifference) > 0.01f)
	{

		m_currentBodyRotation += rotationDifference * deltaTime * 5.0f;
		m_currentBodyRotation = std::fmod(m_currentBodyRotation + glm::pi<float>(), glm::two_pi<float>()) - glm::pi<float>();
		if (m_currentBodyRotation < 0.0f)
		{
			m_currentBodyRotation += glm::two_pi<float>();
		}
		else if (m_currentBodyRotation > glm::two_pi<float>())
		{
			m_currentBodyRotation -= glm::two_pi<float>();
		}
	}
	else
	{
		m_currentBodyRotation = m_targetBodyRotation;
	}
	m_bodyRotTransform->transform = glm::rotate(glm::mat4(1.0f), m_currentBodyRotation, glm::vec3(0.0f, 1.0f, 0.0f));
	switch (m_state)
	{
	case RobotState::reactPhone:
		m_reactPhone(deltaTime, currentTime);
		break;
	case RobotState::reactWindow:
		m_reactWindow(deltaTime, currentTime);
		break;
	case RobotState::pause:
		m_pause(deltaTime, currentTime);
		break;
	case RobotState::reactSculpture:
		m_reactSculpture(deltaTime, currentTime);
		break;
	default:
		break;
	}
}

bool Robot::isStatic() const
{
	if (m_targetPosition == glm::vec2(256.0f, 256.0f))
	{
		return true;
	}
	return glm::length(m_velocity) < 0.1f && glm::length(m_targetPosition - glm::vec2(getPosition().x, getPosition().z)) < 0.1f;
}
RobotState Robot::getState() const
{
	return m_state;
}
void Robot::lookAt(glm::vec3 target)
{
	glm::vec3 position = getPosition();
	glm::vec3 direction = glm::normalize(target - position);
	float angle = std::atan2(direction.x, direction.z);
	m_targetBodyRotation = angle;
	std::cout << "Robot body rotation: " << m_targetBodyRotation << std::endl;
	std::cout << "current body rotation: " << m_currentBodyRotation << std::endl;
	m_head->focusEyes(target);
}
void Robot::setPosition(glm::vec3 position)
{
	m_robotPosTransform->transform = glm::translate(glm::mat4(1.0f), position);
}

void Robot::m_animateScale()
{

	m_robotScaleTransform->transform = glm::scale(glm::mat4(1.0f), glm::vec3(m_robotWidth, m_robotHeight, m_robotWidth));
}

void Robot::m_setBodyTranslate(float translateY)
{
	m_bodyPosTransform->transform = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, translateY, 0.0f));
}

void Robot::m_setHeadTranslate(float translateY)
{
	m_headPosTransform->transform = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, translateY, 0.0f));
}