#include "Transform.h"
#include "GameObject.h"

namespace vdk_EC
{
void Transform::setChildren(GameObject *g)
{
    if (g != nullptr)
    {
        Transform *t = static_cast<Transform *>(g->getComponent("Transform"));
        if(t != nullptr && t->getParent() != this && t != this)
        {
            if(t->getParent() != nullptr)
                t->getParent()->deleteChildren(g);

            t->setParent(getGameObject());

            children.push_back(t);
        }
    }
    
        
}

bool Transform::deleteChildren(GameObject *g)
{
    if (g != nullptr && !children.empty())
    {
        Transform *t = static_cast<Transform *>(g->getComponent("Transform"));
        if (t != nullptr)
        {
            std::list<Transform *>::iterator it;
            for(it = children.begin(); it != children.end(); ++it)
            {
                if(*it == t)
                {
                    children.erase(it);
                    t->setParent(nullptr);
                    return true;
                }
            }
        }
        
    }
    return false;
}

inline void Transform::setParent(GameObject *g)
{
    parent = static_cast<Transform *>(g->getComponent("Transform"));
}


VDK_API void Transform::setActiveAllChildren(bool active)
{
    for (auto t : children)
    {
        t->getGameObject()->setActiveInHierarchy(active);
    }
}
} // namespace vdk_EC