#pragma once

#include "GameObject.h"
#include "Scene.h"

#include "Transform.h"

namespace vdk_EC {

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