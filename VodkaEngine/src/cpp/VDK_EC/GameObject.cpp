#pragma once

#include "GameObject.h"
#include "Scene.h"
#include "DebugMain.h"

namespace vdk_EC
{
const std::string &GameObject::getSceneUid() const
{
    return _scene->_name;
    // TODO: Insertar una instrucci�n "return" aqu�
}

VDK_API GameObject *const GameObject::findObjectByUid(uid_t id) const
{
	try {
		return _scene->_gameObjectList.at(id);
	}
	catch (std::exception& e) {
		vdk_debug::warning("No se encontro el objeto");
	}
	//este metodo es totalmente auxiliar para poder ir desarrollando (Luis)
}

GameObject::~GameObject()
{
		//hace una destruccion optimizada que eliminar todos sus componentes con remove
		_scene->destroyGameObject(this);
	}

	

	

}