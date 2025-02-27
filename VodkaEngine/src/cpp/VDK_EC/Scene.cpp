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

	//metodo auxiliar para obtener el tipo de un componente a partir de su nombre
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

	//destruir un gameObject de manera optimizada
	//solo agregamos los ids a las listas correspondientes, sin usar erase ya que la lista se va a destruir
	void Scene::destroyGameObject(GameObject* gameObject)
	{	

		//destruccion de sus componentes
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
		
		//destruccion del propio GameObject

	}


#pragma region Funciones componentes con string para carga de escenas


	Component* Scene::addComponent(std::string const& typeName, GameObject* gameObject, SerializedObject obj)
	{



		return nullptr;
	}

	void Scene::removeComponent(std::string const& typeName, GameObject* gameObject)
	{
		auto& list = gameObject->_components;
		auto comp = list.find(typeName);

		//si el componente esta en la lista
		if (comp != list.end()) {

			//obtenemos el tipo/grupo de componentes al que pertenece este componente
			CompType compType = getCompType(typeName);
			uid_t compUID = comp->second->_uid;

			if (compType == CompType::UI) {
				//agregar a lista de toBeDeleted de UI
				_compDataUI.toBeDeleted.push_back(compUID);
			}
			else {

				int index = compType == CompType::UPDATE ? _compDataGenericList.size() - 1 : (int)compType;

				//agregar a lista de toBeDeleted de componentes de su grupo correspondiente
				_compDataGenericList[index].toBeDeleted.push_back(compUID);
			}

			//se quita de la lista de componentes de la entidad
			//despues de hacer removeComponent se espera que getComponent devuelva nullptr
			gameObject->_components.erase(comp);

		}

		//si el componente no esta en la lista, no hacemos nada
	}

	Component* Scene::getComponent(std::string const& typeName, GameObject* gameObject)
	{
		auto& list = gameObject->_components;
		auto comp = list.find(typeName);

		return comp != list.end() ? comp->second : nullptr;
	}

	bool Scene::hasComponent(std::string const& typeName, GameObject* gameObject) const
	{
		return gameObject->_components.find(typeName) != gameObject->_components.end();
	}


#pragma endregion


	

	
}