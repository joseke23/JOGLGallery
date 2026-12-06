#ifndef ROBOT_H
#define ROBOT_H

#include <sg_node.h>
#include <sg_transform_node.h>
#include <sg_model_node.h>
#include "robot_head.h"

class Robot : public SGNode
{
private:
    float m_animationTime;
    SGTransformNode *m_robotTransform;
    SGTransformNode *m_foot;
    SGTransformNode *m_body;
    RobotHead *m_head;

public:
    bool isOn;
    Robot(ResourceManager &resourceManager, std::string name = "Unnamed Robot Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void animate(float deltaTime);
    void print() override;
    glm::vec3 getPosition() const;
};

#endif