#ifndef SG_NODE
#define SG_NODE
#include <model.h>
#include <light.h>

class SGNode
{
public:
    std::string name;
    SGNode(std::string nodeName = "Unnamed Node");

    virtual void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights);
    void addChild(SGNode *child);
    SGNode *findNodeByName(std::string name);

    virtual void print() = 0;

protected:
    std::vector<SGNode *> children;
};
#endif