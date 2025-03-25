#include "Transform.h"
#include "GameObject.h"
#include "Scene.h"

namespace vdk_EC
{
VDK_API std::vector<float> Transform::getAbsolutePosition()
{
    if(_parent != nullptr)
    {
        // return (position + parent->getPosition()); esto funcionará cuando tengamos los vectores
    }

    return _position;
}

VDK_API void Transform::setAbsolutePosition(std::vector<float> p)
{
    if(_parent != nullptr)
    {
        // position = p - parent->getAbsolutePosition(p);

    } else
        _position = p;
}

VDK_API std::vector<float> Transform::getAbsoluteScale()
{
    if(_parent != nullptr)
    {
        // return (scale * parent.getScale());
    }
    return std::vector<float>();
}

VDK_API void Transform::setAbsoluteScale(std::vector<float> s)
{
    if(_parent != nullptr)
    {
        // scale = s / parent->getAbsoluteScale();
    } else
        _scale = s;
}

VDK_API std::vector<float> Transform::getAbsoluteRotation()
{
    if(_parent != nullptr)
    {
        // return (rotation * parent->getRotation());
    }
    return std::vector<float>();
}

VDK_API void Transform::setAbsoluteRotation(std::vector<float> r)
{
    if(_parent != nullptr)
    {
        // rotation = r / parent->getAbsoluteRotation();
    } else
        _rotation = r;
}

 VDK_API void Transform::addChild(GameObject *g)
{
    if(g != nullptr)
    {
        Transform *t = g->getComponent<Transform>();

        if(t != nullptr && t->getParent() != this && t != this)
        {
            if(t->getParent() != nullptr)
                t->getParent()->derregisterChild(g);

            t->setParent(this);

            _children.push_back(t);
        }
    }
}

 VDK_API bool Transform::derregisterChild(GameObject *g)
{
    if(g != nullptr && !_children.empty())
    {
        Transform *t = g->getComponent<Transform>();
        if(t != nullptr)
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

VDK_API void Transform::onDestroy()
{
    for(auto t : _children)
    {
        t->getGameObject()->Destroy();
    }
}

void Transform::setActiveAllChildren(bool active)
{
    for (auto t : _children)
    {
        t->getGameObject()->setActiveInHierarchy(active);
    }
}

void Transform::deleteAllChildren()
{

}
} // namespace vdk_EC