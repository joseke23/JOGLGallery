#ifndef GALLERY_H
#define GALLERY_H
#include <sg_node.h>
#include <phone.h>
#include <robot.h>
#include <sculpture.h>
#include <sg_transform_node.h>
class Gallery : public SGNode
{
private:
    Robot *m_robot;
    // Section 1
    Model m_floor1;
    Model m_leftWall;
    Model m_backWall1;

    Phone *m_phone;
    // Section 2
    Model m_floor2;
    std::vector<Model> m_billboards;

    // Section 3

    Model m_floor3;
    Model m_rightWall;
    Model m_backWall3;

    Sculpture *m_sculpture;

public:
    Gallery(ResourceManager &resourceManager, std::string name = "Unnamed Gallery Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;
};
#endif