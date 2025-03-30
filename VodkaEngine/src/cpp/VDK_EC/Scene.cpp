#pragma once



#include "Scene.h"
#include "ComponentFactory.h"

#include "Transform.h"

namespace vdk_EC {

#pragma region Constructor y destructor

	Scene::Scene()
	{
		//inicializar con el numero de tipos a usar
		_compTypeDataList.resize((int)CompType::TYPES_COUNT);
	}

	Scene::~Scene()
	{
		//borrar todos los elementos de la escena

		//borrar los componentes
		for (auto& it : _compTypeDataList) {

			for (auto& comp : it.enabledComponents) {
				delete comp.second;
			}

			for (auto& comp : it.disabledComponents) {
				delete comp.second;
			}

			for (auto& comp : it.newComponents) {
				delete comp;
			}
		}

		//borrar GameObjects
		for (auto& it : _gameObjectList) {
			delete it.second;
		}

	}

#pragma endregion

#pragma region Metodos auxiliares compType/compData


	//metodo auxiliar para obtener el tipo de un componente a partir de su nombre
	CompType Scene::getCompType(std::string name)
	{
		for (int i = 0; i < compNames.size(); i++) {
			for (auto& s : compNames[i]) {
				if (s == name) return (CompType)i;
			}
		}
		//si no coincide con ninguno es update
		return CompType::UPDATE;
	}

	Scene::CompTypeData& Scene::getCompTypeData(CompType compType, Component* component)
	{
		int index = (int)compType;

		return _compTypeDataList[index];
	}

#pragma endregion

	
#pragma region Gestion de listas de componentes

	//solo quita de la lista correspondiente el objeto, y lo destruye, NO llama a OnDestroy
	void Scene::deleteComponents(componentList& enabled, componentList& disabled, std::vector<std::pair<uid_t, std::string>>& toBeDeleted)
	{

		for (auto& comp : toBeDeleted) {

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
				ComponentFactory::getInstance()->destroyComponent(comp.second, it->second);

				//eliminarlo de la lista correspondiente
				list->erase(it);
			}

		}

		//refrescamos la lista de toBeDeleted
		toBeDeleted.clear();

	}

	//solo agrega el componente a su lista correspondiente, para que entre al bucle de juego, NO llama a awake,start o OnEnable
	void Scene::addComponents(componentList& enabled, componentList& disabled, std::vector<Component*>& newComponents)
	{
		for (auto& comp : newComponents) {

			//solo si se cumplen las 3 esta activo
			if (comp->isEnabled() && comp->_gameObject->isActive() && comp->_gameObject->isActiveInHierarchy()) {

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
	void Scene::changeEnableStateComponents(componentList& enabled, componentList& disabled, std::unordered_set<uid_t>& toChangeEnableState)
	{

		for (uid_t id : toChangeEnableState) {

			//buscar el compoente en los enabled
			auto it = enabled.find(id);

			//si no lo encuentra
			if (it == enabled.end()) {

				//buscarlo en los disabled
				it = disabled.find(id);
				
				//si no lo encuentra
				if (it == disabled.end()) {

					//el componente no esta en ninguna lista (p.e: ha sido destruido)
					//no hacer nada
					continue;
				}
			}

			//aqui es seguro que el componente existe
			Component* comp = it->second;

			bool isEnabled = isComponentEnabledInScene(comp);

			//quitar de una lista y insertar en la otra
			//si no se puede quitar o insertar no pasa nada porque las operaciones fallan pero no modifican el mapa
			if (isEnabled) {
				disabled.erase(id);
				enabled.insert({id,comp});
			}
			else {// disabled
				enabled.erase(id);
				disabled.insert({ id,comp });
			}

		}

	}

	void Scene::awakeAllComponents() {

		for (CompTypeData listComp : _compTypeDataList) {

			for (auto& it : listComp.enabledComponents) {

				it.second->awake();

			}

			for (auto& it : listComp.disabledComponents) {

				it.second->awake();

			}

		}

	}

	void Scene::startAllComponents() {

		for (CompTypeData listComp : _compTypeDataList) {

			for (auto& it : listComp.enabledComponents) {

				it.second->start();

			}

			for (auto& it : listComp.disabledComponents) {

				it.second->start();

			}

		}

	}

	void Scene::enableCheckAllComponents() {

		for (CompTypeData listComp : _compTypeDataList) {

			for (auto& it : listComp.enabledComponents) {

				it.second->onEnable();

			}

		}

	}



#pragma endregion


#pragma region Gestion de metodos GameObject/Component 

	GameObject* Scene::addGameObject()
	{
		GameObject* newGameObject = new GameObject();

		newGameObject->_scene = this;//IMPORTANTE, cambiar esto por active scene (variable estatica?)

		//de momento lo insertamos directamente
		_gameObjectList.insert({ newGameObject->_uid, newGameObject });

		return newGameObject;
	}

	void Scene::destroyGameObject(GameObject* gameObject)
	{	
		//si el objeto ya esta destruido, no se hace nada
		if (!gameObject->_alive) return;

		//indicar que estamos destruyendo el objeto
		gameObject->_alive = false;

		//destruccion de sus componentes
		for (auto& comp : gameObject->_components) {

			//quitar todos sus componentes (llamando a onDisable y onDestroy)
			removeComponent(comp.first, gameObject);
		}
		
		
		//quitar el gameObject de la lista 
		_gameObjectList.erase(gameObject->_uid);

		//destruccion del propio GameObject
		delete gameObject;


		//IMPORTANTE: el onDestroy del transform es el que tiene la responsabilidad de destruir todos los hijos de este
	}


	//para que sea recursivo, el onEnable/onDisable del transform tiene que hacer llamadas a sus hijos
	void Scene::setActive(GameObject* gameObject, bool active)
	{
		//si el gameObject esta muerto, no hacer nada

		if (!gameObject->_alive) return;

		//para cada componente, llamar a onEnable/onDisable si es necesario
		for (auto& compIt : gameObject->_components) {

			Component* comp = compIt.second;

			CompType compType = getCompType(compIt.first);//first es typeName

			CompTypeData& compData = getCompTypeData(compType, comp);

			//si estaba activo
			if (gameObject->_activeInHierarchy && gameObject->_active && comp->_enabled) {

				//si lo desactiva
				if (!active) {
					comp->onDisable();

					//agregar a la lista de toEnable/toDisable
					compData.toChangeEnableState.insert({ comp->_uid });
				}
			}
			else {

				//si estaba desactivado...

				//si con el nuevo cambio estaria activado
				if (gameObject->_activeInHierarchy && active && comp->_enabled) {
				
					comp->onEnable();

					//agregar a la lista de toEnable/toDisable
					compData.toChangeEnableState.insert({ comp->_uid });

				}
			}

		}

		//setActive 
		gameObject->_active = active;

	}


    VDK_API void Scene::setActiveInHierarchy(GameObject *gameObject, bool active)
    {
        // si el gameObject esta muerto, no hacer nada

        if(!gameObject->_alive)
            return;

        // para cada componente, llamar a onEnable/onDisable si es necesario
        for(auto compIt : gameObject->_components)
        {

            Component *comp = compIt.second;

            CompType compType = getCompType(compIt.first); // first es typeName

            CompTypeData &compData = getCompTypeData(compType, comp);

            // si estaba activo
            if(gameObject->_activeInHierarchy && gameObject->_active && comp->_enabled)
            {

                // si lo desactiva
                if(!active)
                {
                    comp->onDisable();

                    // agregar a la lista de toEnable/toDisable
                    compData.toChangeEnableState.insert({comp->_uid});
                }
            } else
            {

                // si estaba desactivado...

                // si con el nuevo cambio estaria activado
                if(active && gameObject->_active && comp->_enabled)
                {

                    comp->onEnable();

                    // agregar a la lista de toEnable/toDisable
                    compData.toChangeEnableState.insert({comp->_uid});
                }
            }
        }

        // setActive
        gameObject->_activeInHierarchy = active;
    }

	//para que sea recursivo, el onEnable/onDisable del transform tiene que hacer llamadas a sus hijos
    VDK_API void Scene::setActiveWithoutOnEnableOnDisable(GameObject *gameObject, bool active)
	{
		//si el gameObject esta muerto, no hacer nada
		if (!gameObject->_alive) return;

		//setActive 
		gameObject->_active = active;

	}


	void Scene::setEnable(Component* comp, bool enabled)
	{
		CompTypeData& compData = getCompTypeData(comp->_myType, comp);

		//si el componente estaba activo
		if (comp->_enabled && comp->_gameObject->_active && comp->_gameObject->_activeInHierarchy) {

			//si lo desactivamos
			if (!enabled) {
				
				comp->onDisable();

				compData.toChangeEnableState.insert({ comp->_uid });

			}
		}
		else //si el componente no estaba activo
		{

			//si lo activamos
			if (enabled && comp->_gameObject->_active && comp->_gameObject->_activeInHierarchy) {

				comp->onEnable();

				compData.toChangeEnableState.insert({ comp->_uid });
			}
		}

		//actualizar el estado del componente
		comp->_enabled = enabled;

	}

	VDK_API void Scene::setEnableWithoutOnEnableOnDisable(Component* comp, bool enabled)
	{

		//actualizar el estado del componente
		comp->_enabled = enabled;

	}

	GameObject* Scene::instantiate(
		GameObject* original, Transform* copyParent,
		std::unordered_map<uid_t, uid_t>& copiedObjectsList,
		std::unordered_map<uid_t,VDK_Object*>& newObjectsList, 
		std::vector<Component*>& newComponentsList) {
		
		//copiar el GameObject
		GameObject* copy = new GameObject(*original);

		//asignarle un nuevo UID y limpiar su lista de componentes
		copy->_components.clear();

		//insertar el nuevo elemento a la lista
		newObjectsList.insert({ copy->getUID(),copy });


		copiedObjectsList.insert({ original->getUID(),copy->getUID() });


		for (auto& comp : original->_components) {

			//para cada componente, llamar al clone del component
			Component* compCopy = comp.second->clone();

			//asignarle un nuevo UID y asignarle el GameObject que acabamos de crear
			compCopy->_gameObject = copy;

			//agregar el componente a la lista de componentes del gameObject
			copy->_components.insert({ comp.first,compCopy });

			//insertar el nuevo elemento a la lista
			newObjectsList.insert({ compCopy->getUID(),compCopy });

			//insertar en la lista de nuevos componentes
			newComponentsList.push_back(compCopy);


			copiedObjectsList.insert({ comp.second->getUID(),compCopy->getUID()});
		}


		Transform* copyTransform = copy->getComponent<Transform>();
		Transform* originalTransform = original->getComponent<Transform>();

		//si el GameObject original tiene hijos, repetir el proceso recursivamente con todos los gameObjects hijos
		if (copyTransform != nullptr) {

			//actualizamos el padre de nuestro transform
			copyTransform->setParent(copyParent);

			//limpiamos la lista de hijos
			copyTransform->_children.clear();

			//para cada hijo del original
			for (auto& hijo : originalTransform->_children) {

				//copiar el objeto hijo
				GameObject* gameObjectHijoCopia = instantiate(hijo->getGameObject(), copyTransform,copiedObjectsList, newObjectsList,newComponentsList);

				//agregar la copia como hijo nuestro
				copyTransform->addChild(gameObjectHijoCopia);
			}
		}

		//devolver el gameObject copiado
		return copy;
	}


	GameObject* Scene::instantiate(GameObject* original)
	{
		std::unordered_map<uid_t, VDK_Object*> newObjectsList;
		std::unordered_map<uid_t, uid_t> copiedObjectsList;

		std::vector<Component*> newComponentsList;

		//copiamos el orignal, con padre nullptr
		GameObject* copy = instantiate(original,nullptr,copiedObjectsList, newObjectsList,newComponentsList);


		//despues de haber creado todos los componentes (y agregarlos a las listas correspondientes)
		//ejecutar el awake de todos, y despues ejecutar el start de todos

		//arreglar referencias
		for (auto& comp : newComponentsList) {

			for (auto& ref : comp->_references) {

				if (ref->getVDK_Object()->getUID() == 0) {
					ref->setVDK_Object(comp);
				}

			}


		}

		/*
		//copiar el GameObject
		GameObject* copy = new GameObject(*original);

		//asignarle un nuevo UID y limpiar su lista de componentes
		copy->_components.clear();


		for (auto& comp : original->_components) {

			//para cada componente, llamar al clone del component

			Component* compCopy =  comp.second->clone();

			//asignarle un nuevo UID y asignarle el GameObject que acabamos de crear
			compCopy->_gameObject = copy;

			//agregar el componente a la lista de componentes del gameObject
			copy->_components.insert({comp.first,compCopy});
		}
		*/
		
		

		
		/*
		estamos copiando el estado actual del objeto, para los objetos vivos se copian todos los atributos 
		en el instante de la copia, (lo esperado), el unico problema son las referencias a GameObjects/Components las cuales
		como tambien se estan copiando, en el caso de las referencias "internas" genera problemas

		en los prefabs, el problema de referencias internas es aun mas grave , ya que habria punteros a componentes del prefab
		cosa que no queremos en ningun caso porque podriamos modificarlos sin querer
		
		*/


		/*
		para la gestion de referencias, los componentes deben tener una lista de referencias
		hay una clase template Reference<T> para crear Component* o GameObject* y que se agregen a esa lista inmediatamente
		cuando se copia un objeto, se recorre esa lista y si la referencia era interna se cambia su valor

		la clase reference es solo un wrapper que tiene el UID y tiene el * operator sobrecargado para acceder al elemento en cuestion

		*/

		return nullptr;
	}


#pragma endregion


#pragma region Metodos de inicializacion

	void Scene::setGameObjectId(GameObject* gameObject, uid_t id) {

		if (!gameObject->_alive) return;

		gameObject->_uid = id;
	}

	void Scene::setComponentId(Component* comp, uid_t id) {

		comp->_uid = id;
	}

	void Scene::initComponent(std::unordered_map<std::string, SerializedObject> const& map, Component* component)
	{
		component->initSerializedFields(map);
	}


#pragma endregion



#pragma region Funciones componentes con string 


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
		Component* newComponent =  ComponentFactory::getInstance()->createComponent(typeName);

		//marcamos el ultimo componente creado porque las referencias ya se han registrado
		UID_Manager::setLastComponentCreated(nullptr);

		CompType compType = getCompType(typeName);

		newComponent->_gameObject = gameObject;
		newComponent->_myType = compType;

		//agregar el componente a la lista de componentes de la entidad 
		//despues de addComponent se espera que getComponent devuelva el componente

		gameObject->_components.insert({typeName,newComponent });

		//agregar el componente a lista de new components

		CompTypeData& compData = getCompTypeData(compType, newComponent);

		compData.newComponents.push_back(newComponent);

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
			
			CompTypeData& compData = getCompTypeData(compType, comp->second);

			compData.toBeDeleted.push_back({ compUID, typeName });


			//se ejecuta su onDisable y onDestroy
			comp->second->onDisable();
			comp->second->onDestroy();

			//se marca el componente como muerto
			comp->second->_alive = false;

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