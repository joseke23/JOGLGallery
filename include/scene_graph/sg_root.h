#ifndef SG_ROOT
#define SG_ROOT
#include <sg_node.h>
class SGRoot
{
public:
    void traverse();
    std::vector<Model> models;
    std::vector<Light> lights;
    std::SGNode root;
}
