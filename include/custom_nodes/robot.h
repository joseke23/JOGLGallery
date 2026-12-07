#ifndef ROBOT_H
#define ROBOT_H

#include <sg_node.h>
#include <sg_transform_node.h>
#include <sg_model_node.h>
#include "robot_head.h"
/*
The robot handles its own transformations around the gallery with the robot transform
The foot transform lifts the foot up to touch 0,0
The foot model handles rotation
The body transform handles the body's rotation on the surface of the foot
The head transform handles the head's rotation on the body

The robot class manages the body and foot and gives instructions to the head
*/
enum class RobotState
{
    angry,
    awe,
    bow,
    shock,
    neutral
};
class Robot : public SGNode
{
private:
    glm::vec2 m_targetPosition;

    SGTransformNode *m_robotTransform;

    SGTransformNode *m_footTransform;
    SGModelNode *m_footModel;

    SGTransformNode *m_bodyTransform;
    SGModelNode *m_bodyModel;

    RobotHead *m_head;
    // Body and head
    RobotState m_state;
    float m_animationTime;
    void m_animateBody(float deltaTime, float currentTime);

    void m_animateAngry(float deltaTime, float currentTime);
    void m_animateAwe(float deltaTime, float currentTime);
    void m_animateBow(float deltaTime, float currentTime);
    void m_animateShock(float deltaTime, float currentTime);

    // Foot
    void m_animateMovement(float deltaTime, float currentTime);
    void m_animateRoll(float deltaTime, glm::vec2 direction);

    glm::vec2 m_rollDirection;

public:
    bool isOn;

    Robot(ResourceManager &resourceManager, std::string name = "Unnamed Robot Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void animate(float deltaTime, float currentTime);
    void print() override;
    void goTo(glm::vec2 position, float deltaTime);
    void setState(RobotState state);
    glm::vec3 getPosition() const;
};

#endif