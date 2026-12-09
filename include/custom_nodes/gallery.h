#ifndef GALLERY_H
#define GALLERY_H
#include <sg_node.h>
#include <phone.h>
#include <robot.h>
#include <sculpture.h>
#include <sg_transform_node.h>
#include <sg_model_node.h>
class Gallery : public SGNode
{
private:
    Robot *m_robot;
    // Section 1
    SGModelNode *m_floor1;
    SGModelNode *m_leftWall;
    SGModelNode *m_backWall1;

    Phone *m_phone;
    // Section 2
    SGModelNode *m_floor2;
    SGModelNode *m_backWall2Bot;
    SGModelNode *m_backWall2Top;
    SGModelNode *m_backWall2Left;
    SGModelNode *m_backWall2Right;
    SGModelNode *m_window;
    std::vector<Material *> m_billboardMaterials;
    std::vector<SGModelNode *> m_billboards;

    // Section 3

    SGModelNode *m_floor3;
    SGModelNode *m_rightWall;
    SGModelNode *m_backWall3;

    Sculpture *m_sculpture;

public:
    Gallery(ResourceManager &resourceManager, std::string name = "Unnamed Gallery Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;
};
#endif