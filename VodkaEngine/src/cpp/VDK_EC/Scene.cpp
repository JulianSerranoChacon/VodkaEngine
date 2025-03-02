#pragma once



#include "Scene.h"
#include "ComponentFactory.h"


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

	void Scene::initSerializedFields()
	{
	}

	//solo quita de la lista correspondiente el objeto, y lo destruye, NO llama a OnDestroy
	void Scene::deleteComponents(componentList& enabled, componentList& disabled, std::vector<std::pair<uid_t, std::string>>& toBeDeleted)
	{

		for (auto comp : toBeDeleted) {

			componentList* list = nullptr;

			//buscar a que lista pertenece el componente
			auto it = enabled.find(comp.first);

			if (it != enabled.end()) {

				list = &enabled;
			}
			else {

				it = disabled.find(comp.first);

				if (it != disabled.end()) {
					list = &disabled;
				}
			}

			//si el componente pertenece a una lista eliminarlo
			if (list != nullptr) {

				//destruir el propio componente con la factoria
				ComponentFactory::Instance().destroyComponent(comp.second, it->second);

				//eliminarlo de la lista correspondiente
				list->erase(it);
			}

		}

		//refrescamos la lista de toBeDeleted
		toBeDeleted.clear();

	}

	//solo agrega el componente a su lista correspondiente, para que entre al bucle de juego, NO llama a awake,start o OnEnable
	void Scene::addComponents(componentList& enabled, componentList& disabled, std::vector<Component*> newComponents)
	{
		for (auto comp : newComponents) {

			//solo si se cumplen las 2 esta activo
			if (comp->isEnabled() && comp->_gameObject->isActive()) {

				//agregar a lista de enabled
				enabled.insert({ comp->_uid,comp });
			}
			else {
				//agregar a lista de disabled
				disabled.insert({ comp->_uid,comp });
			}
		}
	}

	//cambia los componentes de lista, NO llama a OnEnable/OnDisable
	void Scene::enableComponents(componentList& enabled, componentList& disabled, std::vector<uid_t> toEnableComponents)
	{
		swapComponentsInList(enabled, disabled, toEnableComponents);
	}

	//cambia los componentes de lista, NO llama a OnEnable/OnDisable
	void Scene::disableComponents(componentList& enabled, componentList& disabled, std::vector<uid_t> toDisableComponents)
	{
		swapComponentsInList(disabled, enabled, toDisableComponents);
	}

	void Scene::swapComponentsInList(componentList& dest, componentList& source, std::vector<uid_t> toSwapComponents)
	{
		for (auto id : toSwapComponents) {

			auto compIt = source.find(id);

			if (compIt != source.end()) {

				Component* comp = compIt->second; 

				//quitarlo de la lista disabled
				source.erase(compIt);

				//agregar a la lista enabled
				dest.insert({ id,comp });
			}
		}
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
				_compDataUI.toBeDeleted.push_back({ static_cast<Component*>(comp.second)->_uid,comp.first });
			}
			else {

				int index = compType == CompType::UPDATE ? _compDataGenericList.size() - 1 : (int)compType;

				//agregar a lista de toBeDeleted de componentes de su grupo correspondiente
				_compDataGenericList[index].toBeDeleted.push_back({ static_cast<Component*>(comp.second)->_uid,comp.first });
			}
		}
		
		//destruccion del propio GameObject

	}


#pragma region Funciones componentes con string 



	//esta funcion no deberia poder llamarse desde fuera del cargador de escenas
	//crea el componente y guarda el serializedObject en un map
	Component* Scene::addComponent(std::string const& typeName, GameObject* gameObject, std::unordered_map<std::string, SerializedObject> map)
	{
		//usamos false para NO llamar a awake y start
		Component* comp = addComponent(typeName, gameObject,false);

		//insertar en el map uid/serializedObject
		comp->_uid;
	
		return comp;
	}



	Component* Scene::addComponent(std::string const& typeName, GameObject* gameObject, bool init)
	{
		auto& list = gameObject->_components;
		auto comp = list.find(typeName);

		//si el componente esta en la lista
		if (comp != list.end()) {

			//si el componente ya esta en la lista devolvemos nullptr, y no hacemos nada
			//si el usuario quiere agregar un nuevo componente del mismo tipo , debe hacer remove y despues add
			//de esta manera es consciente de cuando se esta eliminando un componente 
			// y tambien responsable de llamadas a OnDestroy
			return nullptr;
		}
		//si el componente no estaba en la lista del gameObject

		//IMPORTANTE: crear el componente usando la factory
		Component* newComponent =  ComponentFactory::Instance().createComponent(typeName);

		newComponent->_gameObject = gameObject;

		//agregar el componente a la lista de componentes de la entidad 
		//despues de addComponent se espera que getComponent devuelva el componente

		gameObject->_components.insert({typeName,newComponent });

		//agregar el componente a lista de new components
		CompType compType = getCompType(typeName);

		if (compType == CompType::UI) {
			//agregar a la UI
			_compDataUI.newComponents.push_back(newComponent);
		}
		else {

			int index = compType == CompType::UPDATE ? _compDataGenericList.size() - 1 : (int)compType;
			//agregar a la lista que corresponda
			_compDataGenericList[index].newComponents.push_back(newComponent);

		}

		//solo llamar a las funciones de inicializacion si nos lo indican
		if (init) {
			newComponent->awake();
			newComponent->start();
		}

		//devolvemos el componente que acabaos de crear
		return newComponent;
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
				_compDataUI.toBeDeleted.push_back({ compUID, typeName });
			}
			else {

				int index = compType == CompType::UPDATE ? _compDataGenericList.size() - 1 : (int)compType;

				//agregar a lista de toBeDeleted de componentes de su grupo correspondiente
				_compDataGenericList[index].toBeDeleted.push_back({ compUID ,typeName});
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

	bool Scene::hasComponent(std::string const& typeName,const GameObject* gameObject) const
	{
		return gameObject->_components.find(typeName) != gameObject->_components.end();
	}


#pragma endregion


	

	
}