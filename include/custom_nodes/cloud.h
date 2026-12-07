#ifndef CLOUD_H
#define CLOUD_H
#include <sg_node.h>
#include <sg_transform_node.h>
#include <sg_model_node.h>
#include <random>
class Cloud : public SGNode
{
public:
    Cloud(ResourceManager &resourceManager, std::string name = "Unnamed Cloud Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;
    void animate(float deltaTime, float currentTime);

private:
    float m_speed;
    SGTransformNode *m_cloudTransform;
};
#endif