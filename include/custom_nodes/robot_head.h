#ifndef ROBOT_HEAD_H
#define ROBOT_HEAD_H

#include <sg_node.h>
#include <sg_transform_node.h>
#include <sg_model_node.h>
/*
Each eye has a transform node for translation, the model nodes handle rotation
The mandibles have a transform node. Rotating the model causes the mandibles to open and close
*/
extern const float ROBOT_SIZE;
extern const float ROBOT_HEAD_SIZE;
// Foot size is always 1
extern const float ROBOT_BODY_SIZE;

extern const float ROBOT_EYE_SIZE;
extern const float ROBOT_ANTENNA_SIZE;

class RobotHead : public SGTransformNode
{
private:
    float m_animationTime;
    SGModelNode *m_headModel;
    Material *m_headMaterial;

    SGModelNode *m_eyeL1;
    SGModelNode *m_eyeL2;
    SGModelNode *m_eyeL3;
    SGModelNode *m_eyeR1;
    SGModelNode *m_eyeR2;
    SGModelNode *m_eyeR3;
    SGModelNode *m_eyeC;
    Material *m_eyeMaterial;
    SGModelNode *m_antenna;
    SGTransformNode *m_antennaPosTransform;
    SGModelNode *m_mandibleL;
    SGTransformNode *m_mandibleLRotationTransform;
    SGModelNode *m_mandibleR;
    SGTransformNode *m_mandibleRRotationTransform;

    float m_chitterProgress;
    float m_chitterSpeed;
    float m_cuedChitterSpeed;
    void m_animateChitter(float deltaTime, float currentTime);

public:
    bool isOn;
    RobotHead(ResourceManager &resourceManager, std::string name = "Unnamed Robot Head Node");
    void animate(float deltaTime, float currentTime);
    void print() override;

    void setEyeColor(glm::vec3 color);
    void setEyeDilation(float dilation);
    void focusEyes(glm::vec3 target);
    void setHeadColor(glm::vec3 color);
    void setHeadPercentage(float percentage);
    void setAntennaTranslation(float translateY);
    void setMandibleRotation(glm::vec3 rotation);
    void setChitterSpeed(float speed);
};

#endif