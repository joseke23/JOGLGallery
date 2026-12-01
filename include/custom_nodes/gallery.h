#ifndef GALLERY_H
#define GALLERY_H
#include <sg_node.h>
#include <phone.h>
#include <robot.h>
#include <sg_transform_node.h>
class Gallery : public SGNode
{
private:
    std::vector<Model> m_walls;

public:
    Gallery(ResourceManager &resourceManager, std::string name = "Unnamed Gallery Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;
};
#endif