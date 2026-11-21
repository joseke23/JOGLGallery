#ifndef SG_NAME_NODE
#define SG_NAME_NODE
#include <sg_node.h>
class SGNameNode : public SGNode
{
public:
    std::string name;
    SGNameNode(std::string name = "Unnamed Node");
    void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) override;
    void print() override;

protected:
    Model model;
};
#endif