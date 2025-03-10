#include "Transform.h"
#include "GameObject.h"

namespace vdk_EC
{
inline std::vector<float> Transform::getAbsolutePosition()
{
    if (_parent != nullptr)
    {
        //return (position + parent->getPosition()); esto funcionará cuando tengamos los vectores
    }

    return _position;
}

inline void Transform::setAbsolutePosition(std::vector<float> p)
{
    if(_parent != nullptr)
    {
        //position = p - parent->getAbsolutePosition(p);

    } 
    else
        _position = p;
}

inline std::vector<float> Transform::getAbsoluteScale()
{
    if (_parent != nullptr)
    {
        //return (scale * parent.getScale());
    }
    return std::vector<float>();
}

inline void Transform::setAbsoluteScale(std::vector<float> s)
{
    if (_parent != nullptr)
    {
        //scale = s / parent->getAbsoluteScale();
    } 
    else
        _scale = s;
}

inline std::vector<float> Transform::getAbsoluteRotation()
{
    if (_parent != nullptr)
    {
        //return (rotation * parent->getRotation());
    }
    return std::vector<float>();
}

inline void Transform::setAbsoluteRotation(std::vector<float> r)
{
    if(_parent != nullptr)
    {
        // rotation = r / parent->getAbsoluteRotation();
    } else
        _rotation = r;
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

            _children.push_back(t);
        }
    }
    
        
}

bool Transform::deleteChildren(GameObject *g)
{
    if (g != nullptr && !_children.empty())
    {
        Transform *t = static_cast<Transform *>(g->getComponent("Transform"));
        if (t != nullptr)
        {
            std::list<Transform *>::iterator it;
            for(it = _children.begin(); it != _children.end(); ++it)
            {
                if(*it == t)
                {
                    _children.erase(it);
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
    _parent = t;
}


VDK_API void Transform::setActiveAllChildren(bool active)
{
    for (auto t : _children)
    {
        t->getGameObject()->setActiveInHierarchy(active);
    }
}
} // namespace vdk_EC