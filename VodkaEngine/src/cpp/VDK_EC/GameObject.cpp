#pragma once

#include "GameObject.h"
#include "Scene.h"

#include "Transform.h"

namespace vdk_EC {

	GameObject::~GameObject() {
		//hace una destruccion optimizada que eliminar todos sus componentes con remove
		_scene->destroyGameObject(this);
	}

	

	

}