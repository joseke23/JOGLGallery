#ifndef SCULPTURE_H
#define SCULPTURE_H
#include <sg_node.h>
#include <sg_transform_node.h>
#include <sg_light_node.h>
#include <sg_model_node.h>
class Sculpture : public SGNode
{
private:
    Material *m_sculptureMaterial;
    Material *m_lightMaterial;
    std::vector<const Texture *> m_faceTextures;
    SGTransformNode *m_sculpturePosTransform;
    SGTransformNode *m_sculptureRotationTransform;
    SGLightNode *m_spot;
    SGModelNode *m_sculptureModel;
    SGTransformNode *m_stalkTransform;
    float m_animationTime;
    int m_textureIndex = 0;

public:
    bool discoMode;
    float intensity;
    float speed;

    Sculpture(ResourceManager &resourceManager, std::string name = "Unnamed Sculpture Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;
    void animate(float deltaTime, float currentTime);
    glm::vec3 getPosition() const;
    void setTexture(int index);
};
#endif