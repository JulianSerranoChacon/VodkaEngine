#pragma once

#include "GameObject.h"
#include "Scene.h"

namespace vdk_EC
{
const std::string &GameObject::getSceneUid() const
{
    return _scene->_name;
    // TODO: Insertar una instrucción "return" aquí
}

GameObject::~GameObject()
{
		//hace una destruccion optimizada que eliminar todos sus componentes con remove
		_scene->destroyGameObject(this);
	}


	

	

}