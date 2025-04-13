#pragma once

#include "GameObject.h"
#include "Scene.h"
#include "DebugMain.h"

namespace vdk_EC
{
	const std::string& GameObject::getSceneUid() const
	{
		return _scene->_name.value();
	}

	const Scene* GameObject::getScene() const
	{
		return _scene;
	}

	VDK_API GameObject* const GameObject::findObjectByUid(uid_t id) const
	{
		try {
			return _scene->_gameObjectList.at(id);
		}
		catch (std::exception& e) {
			vdk_debug::warning("No se encontro el objeto");
		}
		//este metodo es totalmente auxiliar para poder ir desarrollando (Luis)
	}


	GameObject::~GameObject() {
		_scene->destroyGameObject(this);
	}

	std::vector<Component*> GameObject::getAllComponents() {

		std::vector<Component*> buffer;

		for (auto c : _components) {
			buffer.push_back(c.second);
		}

		return buffer;
	}


}