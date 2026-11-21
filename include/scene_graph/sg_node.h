#ifndef SG_NODE
#define SG_NODE
#include <model.h>
#include <light.h>

class SGNode
{
public:
    bool dirty = true; // Don't think I'll implement dirty flags but maybe for later
    void addChild(SGNode *child);

    virtual void traverse(const glm::mat4 &parentTransform, std::vector<Model> &models, std::vector<Light> &lights) = 0;
    virtual void print() = 0;

protected:
    std::vector<SGNode *> children;
}
#endif