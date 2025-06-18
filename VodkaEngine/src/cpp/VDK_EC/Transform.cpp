#include "Transform.h"
#include "GameObject.h"
#include "Scene.h"
#include <cmath>
#include "VDK_Debug/DebugMain.h"

namespace vdk_EC
{
VDK_API vdk_Utils::Vektor3 Transform::getAbsolutePosition()
{
    if(_parent != nullptr)
    {
		vdk_Utils::Vektor3 ps = _parent->getAbsoluteScale();
        vdk_Utils::Vektor3 scaled_position = vdk_Utils::Vektor3(_position.getX()*ps.getX(), _position.getY()*ps.getY(), _position.getZ()*ps.getZ());

        return (_parent->getAbsolutePosition() + (_parent->getAbsoluteRotation() * scaled_position));
    }

    return _position;
}

VDK_API void Transform::setAbsolutePosition(const vdk_Utils::Vektor3 &p)
{
    if(_parent != nullptr)
    {
		vdk_Utils::Vektor3 ps = _parent->getAbsoluteScale();
        vdk_Utils::Vektor3 withoutScale = _parent->getAbsoluteRotation().inverse() * (p - _parent->getAbsolutePosition());

		_position = vdk_Utils::Vektor3(withoutScale.getX() / ps.getX(), withoutScale.getY() / ps.getY(), withoutScale.getZ() / ps.getZ());

    } else
        _position = p;
}

VDK_API vdk_Utils::Vektor3 Transform::getAbsoluteScale()
{
    if(_parent != nullptr)
    {
		vdk_Utils::Vektor3 sp = _parent->getAbsoluteScale();
        return vdk_Utils::Vektor3(_scale.getX()*sp.getX(), _scale.getY()*sp.getY(), _scale.getZ()*sp.getZ());
    }
    return _scale;
}

VDK_API void Transform::setAbsoluteScale(const vdk_Utils::Vektor3& s)
{
    if(_parent != nullptr)
    {
        vdk_Utils::Vektor3 sp = _parent->getAbsoluteScale();
        _scale = vdk_Utils::Vektor3(s.getX()/sp.getX(), s.getY()/sp.getY(), s.getZ()/sp.getZ()); 
    } else
        _scale = s;
}

 vdk_Utils::Katernion Transform::getAbsoluteRotation()
{
    if(_parent != nullptr)
    {
        return _parent->getAbsoluteRotation() * _rotation;
    }
    return _rotation;
}

 void Transform::setAbsoluteRotation(vdk_Utils::Katernion r)
{
    if(_parent != nullptr)
    {
        _rotation = r * _parent->getAbsoluteRotation().inverse();
    } else
        _rotation = r;
}

void Transform::lookAt(const vdk_Utils::Vektor3 target)
{
    vdk_Utils::Vektor3 direction = target - getAbsolutePosition();
    direction.normalize();

    vdk_Utils::Vektor3 forward(0, 0, -1);

    // eje de rotacion
    vdk_Utils::Vektor3 axis = forward.cross(direction); 
    axis.normalize();

    float angle = acos(forward.dot(direction)); // angulo en radianes

    float halfAngle = angle * 0.5f;
    float s = sin(halfAngle);

    _rotation = vdk_Utils::Katernion(cos(halfAngle), axis.getX() * s, axis.getY() * s, axis.getZ() * s);
}


/*
VDK_API vdk_Utils::Vektor3 Transform::forward()
{
    vdk_Utils::Vektor3 rot = _rotation.toEuler();

    vdk_Utils::Vektor3 forward;

    rot.setX(rot.getX() * 3.14 / 180);
    rot.setY(rot.getY() * 3.14 / 180);
    rot.setZ(rot.getZ() * 3.14 / 180);

    forward.setX(cos(rot.getY()));
    forward.setY(-tan(rot.getX()));
    forward.setZ(-sin(rot.getY()));

    return forward;
}

VDK_API vdk_Utils::Vektor3 Transform::up()
{
    vdk_Utils::Vektor3 rot = _rotation.toEuler();

    vdk_Utils::Vektor3 up;

    rot.setX(rot.getX() * 3.14 / 180);
    rot.setY(rot.getY() * 3.14 / 180);
    rot.setZ(rot.getZ() * 3.14 / 180);

    up.setX(sin(rot.getX()));
    up.setY(cos(rot.getX()) * cos(rot.getZ()));
    up.setZ(cos(rot.getX()) * sin(rot.getZ()));

    return up;
}
*/

VDK_API vdk_Utils::Vektor3 Transform::forward()
{
    return _rotation * vdk_Utils::Vektor3(0, 0, -1);
}

VDK_API vdk_Utils::Vektor3 Transform::up()
{
    return _rotation * vdk_Utils::Vektor3(0, 1, 0);
}

VDK_API vdk_Utils::Vektor3 Transform::right()
{
    return _rotation * vdk_Utils::Vektor3(1, 0, 0);
}

void Transform::addChild(GameObject *g)
{
    if(g != nullptr)
    {
        Transform *t = g->getComponent<Transform>();
        

        if(t != nullptr && t->getParent() != this && t != this)
        {
            vdk_Utils::Vektor3 p = t->getAbsolutePosition();
            vdk_Utils::Vektor3 s = t->getAbsoluteScale();
            vdk_Utils::Katernion r = t->getAbsoluteRotation();

            if(t->getParent() != nullptr)
                t->getParent()->derregisterChild(g);

            t->setParent(this);
            t->setAbsolutePosition(p);
            t->setAbsoluteScale(s);
            t->setAbsoluteRotation(r);

            _children.push_back(t);
        }
        else
        {
            vdk_debug::warning(vdk_debug::getLoc(), "Transform::addChild, the transform in this object is not valid. Check wheater it exists, is already a child, or is trying to adopt itself");
        }
    }
    else
		vdk_debug::warning(vdk_debug::getLoc(), "Transform::addChild, Trying to add a null gameobject as child");
}

  bool Transform::derregisterChild(GameObject *g)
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


void Transform::awake()
{
   
}
void Transform::onDestroy()
{
    if (getGameObject()->isAlive()) { //si esta vivo, solo desregistramos los hijos

        
        while (_children.size() > 0) {
            auto t = _children.begin();
            derregisterChild((*t)->getGameObject());

        }
      
    }
    else { //si esta muerto, hacemos delete de los hijos


        while (_children.size() > 0) { // lo recorremos asi porque el propio hijo se encarga de desregistrarse
            auto t = _children.begin();
            (*t)->getGameObject()->Destroy();
        }


    }

    //en cualquier caso, nos desregistramos del padre

    if (_parent != nullptr) {

        _parent->derregisterChild(getGameObject());
    }


}

void Transform::setActiveAllChildren(bool active)
{
    for (auto t : _children)
    {
        t->getGameObject()->setActiveInHierarchy(active);
    }
}

void Transform::addInitialChild(GameObject* g)
{
    if (g != nullptr)
    {
        Transform* t = g->getComponent<Transform>();


        if (t != nullptr && t->getParent() != this && t != this)
        {
            if (t->getParent() != nullptr)
                t->getParent()->derregisterChild(g);

            t->setParent(this);

            _children.push_back(t);
        }
    }

}


void Transform::initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map)
{
    float x = 0;
    float y = 0;
    float z = 0;

    auto iterator = map.find("position");
    if(iterator != map.end())
    {
        auto it = (*iterator->second.getMap()).begin();
        
        x = it->second.getCastedBasicValue<float>();
        it++;

        y = it->second.getCastedBasicValue<float>();
        it++;

        z = it->second.getCastedBasicValue<float>();
    }
    _position = vdk_Utils::Vektor3(x,y,z);

	x = 0;
	y = 0;
	z = 0;
	float e = 1;

	iterator = map.find("rotation");
	if (iterator != map.end())
	{
		auto it = (*iterator->second.getMap()).begin();
		e = it->second.getCastedBasicValue<float>();
		it++;
		x = it->second.getCastedBasicValue<float>();
		it++;
		y = it->second.getCastedBasicValue<float>();
		it++;
		z = it->second.getCastedBasicValue<float>();
	}

	_rotation = vdk_Utils::Katernion(e, x, y, z);

    x = 1;
    y = 1;
    z = 1;
    iterator = map.find("scale");
    if(iterator != map.end())
    {
        auto it = (*iterator->second.getMap()).begin();

        x = it->second.getCastedBasicValue<float>();
        it++;

        y = it->second.getCastedBasicValue<float>();
        it++;

        z = it->second.getCastedBasicValue<float>();
    }

    _scale = vdk_Utils::Vektor3(x, y, z);

    iterator = map.find("children");
    _initializeChildrenList.clear();
    if (iterator != map.end())
    {
        for (auto it = iterator->second.getMap().value().begin(); it != iterator->second.getMap().value().end(); ++it)
        {
            int id = it->second.getCastedBasicValue<int>();
            if (id != -1)
                _initializeChildrenList.push_back(id);
        }
    }
    for (int id : _initializeChildrenList)
    {
        addInitialChild(getGameObject()->findObjectByUid(id));
    }
    
}


} // namespace vdk_EC