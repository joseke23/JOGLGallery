#ifndef DOG_H
#define DOG_H

#include "sg_node.h"
#include "sg_model_node.h"
#include "sg_transform_node.h"

class Dog : public SGNode
{
private:
    SGModelNode *m_dogModel;

public:
    Dog(ResourceManager &resourceManager, std::string name = "Unnamed Dog Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;
    void animate(float deltaTime, float currentTime);
};

#endif // DOG_H