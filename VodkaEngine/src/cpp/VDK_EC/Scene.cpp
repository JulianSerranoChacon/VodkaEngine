#pragma once



#include "Scene.h"


namespace vdk_EC {


	Scene::Scene()
	{
		//inicializar con el numero de tipos a usar
		_compDataGenericList.resize((int)CompType::UPDATE);
	}

	Scene::~Scene()
	{
		//borrar todos los elementos de la escena

	}

	Scene::CompType Scene::getCompType(std::string name)
	{
		for (int i = 0; i < compNames.size(); i++) {
			for (auto s : compNames[i]) {
				if (s == name) return (Scene::CompType)i;
			}
		}
		//si no coincide con ninguno es update
		return Scene::CompType::UPDATE;
	}

	//solo agregamos los ids a las listas correspondientes, sin usar erase ya que la lista se va a destruir
	void Scene::destroyGameObject(GameObject* gameObject)
	{
		for (auto comp : gameObject->_components) {

			auto compType = getCompType(comp.first);

			//agregar a lista de toBeDeleted de componentes
			if (compType == CompType::UI) {
				//agregar a lista de toBeDeleted de UI
				_compDataUI.toBeDeleted.push_back(static_cast<Component*>(comp.second)->_uid);
			}
			else {

				int index = compType == CompType::UPDATE ? _compDataGenericList.size() - 1 : (int)compType;

				//agregar a lista de toBeDeleted de componentes de su grupo correspondiente
				_compDataGenericList[index].toBeDeleted.push_back(static_cast<Component*>(comp.second)->_uid);
			}
		}
		

	}


	
}