#pragma once

#include "GameObject.h"
#include "Scene.h"

namespace vdk_EC {

	GameObject::~GameObject() {
		//hace una destruccion mas optimizada que eliminar todos sus componentes con remove
		_scene->destroyGameObject(this);
	}

}