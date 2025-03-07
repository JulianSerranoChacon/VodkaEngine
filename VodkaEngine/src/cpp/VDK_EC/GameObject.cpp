#pragma once

#include "GameObject.h"
#include "Scene.h"

#include "Transform.h"

namespace vdk_EC {

	GameObject::~GameObject() {
		//hace una destruccion optimizada que eliminar todos sus componentes con remove
		_scene->destroyGameObject(this);
	}

    inline void GameObject::setActiveInHierarchy(bool b)
    {
        _activeInHierarchy = b;

		//esta es la idea. Se haría igual en el setActive
		/*if (hasComponent(Transform))
		{
                    transform = getComponent(Transform);
                    transform.setActiveAllChildren(b);
		}*/

    }

	

	

}