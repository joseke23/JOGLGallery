#ifndef robot_h
#define robot_h

#include <sg_node.h>
#include <sg_transform_node.h>

class Robot : public SGNode
{
private:
    float m_animationTime;
    SGTransformNode *m_foot;
    SGTransformNode *m_body;
    SGTransformNode *m_head;

public:
    bool isOn;
    Robot(const ResourceManager &resourceManager, std::string name = "Unnamed Robot Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void animate(float deltaTime);
    void print() override;
    glm::vec3 getPosition() const;
};

#endif