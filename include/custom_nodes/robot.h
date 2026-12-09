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
    neutral,
    reactPhone,
    reactWindow,
    reactSculpture,
    pause
};

class Robot : public SGNode
{
private:
    glm::vec2 m_startPosition;
    glm::vec2 m_targetPosition;
    float m_targetBodyRotation;
    float m_currentBodyRotation;

    SGTransformNode *m_robotPosTransform;
    SGTransformNode *m_robotScaleTransform;

    SGTransformNode *m_footPosTransform;
    SGModelNode *m_footModel;

    SGTransformNode *m_bodyRotTransform;
    SGTransformNode *m_bodyPosTransform;
    SGModelNode *m_bodyModel;

    RobotHead *m_head;
    SGTransformNode *m_headPosTransform;
    // Body and head
    RobotState m_state;
    float m_animationTime;
    void m_animateBody(float deltaTime, float currentTime);

    void m_reactPhone(float deltaTime, float currentTime);
    void m_reactWindow(float deltaTime, float currentTime);
    void m_pause(float deltaTime, float currentTime);
    void m_reactSculpture(float deltaTime, float currentTime);

    float m_robotHeight{1.0f};
    float m_robotWidth{1.0f};
    void m_animateScale();

    void m_setBodyTranslate(float translateY);
    void m_setHeadTranslate(float translateY);

    // Foot
    void m_animateMovement(float deltaTime, float currentTime);
    void m_animateRoll(float deltaTime, glm::vec2 direction);

    float m_rollAnimation;
    glm::vec2 m_velocity;
    glm::vec2 m_acceleration;

public:
    Robot(ResourceManager &resourceManager, std::string name = "Unnamed Robot Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void animate(float deltaTime, float currentTime);
    void print() override;
    int goTo(glm::vec2 position);
    int setState(RobotState state);
    void lookAt(glm::vec3 target);
    glm::vec3 getPosition() const;
    bool isStatic() const;
    RobotState getState() const;
    void setPosition(glm::vec3 position);
};

#endif