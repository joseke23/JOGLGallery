#ifndef ROBOT_HEAD_H
#define ROBOT_HEAD_H

#include <sg_node.h>
#include <sg_transform_node.h>
#include <sg_model_node.h>

class RobotHead : public SGTransformNode
{
private:
    float m_animationTime;
    SGModelNode *m_eyeL1;
    SGModelNode *m_eyeL2;
    SGModelNode *m_eyeL3;
    SGModelNode *m_eyeR1;
    SGModelNode *m_eyeR2;
    SGModelNode *m_eyeR3;
    SGModelNode *m_eyeC;
    SGModelNode *m_antenna;
    SGModelNode *m_mandibleL;
    SGModelNode *m_mandibleR;

public:
    bool isOn;
    RobotHead(ResourceManager &resourceManager, std::string name = "Unnamed Robot Head Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void animate(float deltaTime);
    void print() override;

    void setEyeColor(glm::vec3 color);
    void setEyeDilation(float dilation);
    void setEyeDirection(glm::vec3 direction);
    void setHeadColor(glm::vec3 color);
    void setHeadPercentage(float percentage);
};

#endif