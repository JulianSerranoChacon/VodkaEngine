#include "Transform.h"
#include "GameObject.h"

namespace vdk_EC
{
void Transform::setChildren(GameObject *g)
{
    if (g != nullptr)
    {
        Transform *t = static_cast<Transform *>(g->getComponent("Transform"));
        if(t != nullptr && t->getParent() != getGameObject() && g != getGameObject())
        {
            if(t->getParent() != nullptr)
                static_cast<Transform *>(t->getParent()->getComponent("Transform"))
                    ->deleteChildren(g);

            t->setParent(getGameObject());

            children.push_back(g);
        }
    }
    
        
}

bool Transform::deleteChildren(GameObject *g)
{
    if (g != nullptr && !children.empty())
    {
        std::list<GameObject*>::iterator it;
        for(it = children.begin(); it != children.end(); ++it)
        {
            if (*it == g)
            {
                children.erase(it);
                static_cast<Transform *>(g->getComponent("Transform"))->setParent(nullptr);
                return true;
            }
        }
    }
    return false;
}

inline void Transform::setParent(GameObject *g)
{
    parent = g;
}


VDK_API void Transform::setActiveAllChildren(bool active)
{
    for (int i = 0; i < children.size(); i++)
    {
        if (children[i] != nullptr) //solo porsiaca
        {
            children[i]->setActiveInHierarchy(active);
        }
    }
}
} // namespace vdk_EC