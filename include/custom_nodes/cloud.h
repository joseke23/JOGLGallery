#ifndef CLOUD_H
#define CLOUD_H
#include <sg_node.h>
class Cloud : public SGNode
{
public:
    Cloud(ResourceManager &resourceManager, std::string name = "Unnamed Cloud Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;
    void animate(float deltaTime);

private:
};
#endif