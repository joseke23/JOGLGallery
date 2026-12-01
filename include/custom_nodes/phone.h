#ifndef PHONE_H
#define PHONE_H
#include <sg_node.h>
class Phone : public SGNode
{
private:
    Model m_phoneModel;
    Model m_baseModel;
    std::vector<const Texture *> m_onTextures;
    const Material *m_offMaterial;
    Material *m_phoneMaterial;
    float m_animationTime;

public:
    bool isOn;

    Phone(ResourceManager &resourceManager, std::string name = "Unnamed Phone Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void animate(float deltaTime);
    void print() override;
};

#endif