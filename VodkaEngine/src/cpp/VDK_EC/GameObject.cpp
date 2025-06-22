#include "GameObject.h"
#include "Scene.h"
#include "DebugMain.h"

namespace vdk_EC
{

	VDK_API GameObject* const GameObject::findObjectByUid(uid_t id) const
	{
		try {
			return _scene->_gameObjectList.at(id);
		}
		catch (std::exception e) {
			vdk_debug::warning(vdk_debug::getLoc(), "No se encontro el objeto");
			return nullptr;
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