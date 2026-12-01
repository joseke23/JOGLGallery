#ifndef SCULPTURE_H
#define SCULPTURE_H
#include <sg_node.h>
#include <sg_transform_node.h>
#include <sg_light_node.h>
class Sculpture : public SGNode
{
private:
    const Texture *m_sculptureTexture;
    std::vector<const Texture *> m_faceTextures;
    SGLightNode *m_spot;
    SGTransformNode *m_sculptureTransform;
    SGTransformNode *m_stalkTransform;
    float m_animationTime;

public:
    Sculpture(ResourceManager &resourceManager, std::string name = "Unnamed Sculpture Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;
    void animate(float deltaTime);
};
#endif