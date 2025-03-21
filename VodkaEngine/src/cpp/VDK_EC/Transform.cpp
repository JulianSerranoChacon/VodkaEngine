#include "Transform.h"
#include "GameObject.h"
#include "Scene.h"
//#include "Vektor.h"
namespace vdk_EC
{
VDK_API vdk_Utils::Vektor3& Transform::getAbsolutePosition()
{
    if(_parent != nullptr)
    {
        // return (position + parent->getPosition()); esto funcionará cuando tengamos los vectores
    }

    return _position;
}

VDK_API void Transform::setAbsolutePosition(vdk_Utils::Vektor3 &p)
{
    if(_parent != nullptr)
    {
        _position = p - _parent->getAbsolutePosition(p);

    } else
        _position = p;
}

VDK_API vdk_Utils::Vektor3 &Transform::getAbsoluteScale()
{
    if(_parent != nullptr)
    {
        return (_scale * _parent.getAbsoluteScale());
    }
    return _scale;
}

VDK_API void Transform::setAbsoluteScale(vdk_Utils::Vektor3& s)
{
    if(_parent != nullptr)
    {
        vdk_Utils::Vektor3 sp = _parent->getAbsoluteScale();
        _scale = vdk_Utils::Vektor3(s.getX()/sp.getX(), s.getY()/sp.getY(), s.getZ()/sp.getZ()); 
    } else
        _scale = s;
}

VDK_API vdk_Utils::Katernion Transform::getAbsoluteRotation()
{
    if(_parent != nullptr)
    {
        return _rotation * _parent->getAbsoluteRotation();
    }
    return _rotation;
}

VDK_API void Transform::setAbsoluteRotation(vdk_Utils::Katernion &r)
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
        vdk_Utils::Vektor3 p = t->getAbsolutePosition();
        vdk_Utils::Vektor3 s = t->getAbsoluteScale();
        vdk_Utils::Katernion r = t->getAbsoluteRotation();

        if(t != nullptr && t->getParent() != this && t != this)
        {
            if(t->getParent() != nullptr)
                t->getParent()->derregisterChild(g);

            t->setParent(this);
            t->setAbsolutePosition(p);
            t->setAbsoluteScale(s);
            t->setAbsoluteRotation(r);

            _children.push_back(t);
        }
    }
}

 VDK_API bool Transform::derregisterChild(GameObject *g)
{
    if(g != nullptr && !_children.empty())
    {
        Transform *t = g->getComponent<Transform>();
        vdk_Utils::Vektor3 p = t->getAbsolutePosition();
        vdk_Utils::Vektor3 s = t->getAbsoluteScale();
        vdk_Utils::Katernion r = t->getAbsoluteRotation();
        if(t != nullptr)
        {
            std::list<Transform *>::iterator it;
            for(it = _children.begin(); it != _children.end(); ++it)
            {
                if(*it == t)
                {
                    _children.erase(it);
                    t->setParent(nullptr);
                    t->setAbsolutePosition(p);
                    t->setAbsoluteScale(s);
                    t->setAbsoluteRotation(r);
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

} // namespace vdk_EC