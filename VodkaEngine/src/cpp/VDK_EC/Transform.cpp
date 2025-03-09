#include "Transform.h"
#include "GameObject.h"

namespace vdk_EC
{
inline std::vector<float> Transform::getAbsolutePosition()
{
    if (parent != nullptr)
    {
        //return (position + parent->getPosition()); esto funcionará cuando tengamos los vectores
    }

    return position;
}

inline void Transform::setAbsolutePosition(std::vector<float> p)
{
    if(parent != nullptr)
    {
        //position = p - parent->getAbsolutePosition(p);

    } 
    else
        position = p;
}

inline std::vector<float> Transform::getAbsoluteScale()
{
    if (parent != nullptr)
    {
        //return (scale * parent.getScale());
    }
    return std::vector<float>();
}

inline void Transform::setAbsoluteScale(std::vector<float> s)
{
    if (parent != nullptr)
    {
        //scale = s / parent->getAbsoluteScale();
    } 
    else
        scale = s;
}

inline std::vector<float> Transform::getAbsoluteRotation()
{
    if (parent != nullptr)
    {
        //return (rotation * parent->getRotation());
    }
    return std::vector<float>();
}

inline void Transform::setAbsoluteRotation(std::vector<float> r)
{
    if(parent != nullptr)
    {
        // rotation = r / parent->getAbsoluteRotation();
    } else
        rotation = r;
}

void Transform::setChildren(GameObject *g)
{
    if (g != nullptr)
    {
        Transform *t = static_cast<Transform *>(g->getComponent("Transform"));
        if(t != nullptr && t->getParent() != this && t != this)
        {
            if(t->getParent() != nullptr)
                t->getParent()->deleteChildren(g);

            t->setParent(this);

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

inline void Transform::setParent(Transform *t)
{
    parent = t;
}


VDK_API void Transform::setActiveAllChildren(bool active)
{
    for (auto t : children)
    {
        t->getGameObject()->setActiveInHierarchy(active);
    }
}
} // namespace vdk_EC