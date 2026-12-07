#ifndef SG_ROOT
#define SG_ROOT
#include <sg_node.h>
class SGRoot
{
public:
    SGRoot(SGNode *rootNode = nullptr);
    void traverse();
    SGNode *findNodeByName(std::string nodeName);
    std::vector<Model> models;
    std::vector<Light> lights;
    SGNode *rootNode;
};

#endif