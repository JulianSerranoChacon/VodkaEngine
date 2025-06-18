#pragma once



#include "Scene.h"
#include "ComponentFactory.h"

#include "Transform.h"
#include <assert.h>
#include "VdkException.h"

namespace vdk_EC {


//la escena de prefabs empieza nullprt
Scene* Scene::_prefabsScene = nullptr;

//la escena de instantiate empieza nullprt
Scene* Scene::_instantiateScene = nullptr;


#pragma region Constructor y destructor

	Scene::Scene()
	{
		//inicializar con el numero de tipos a usar
		_compTypeDataList.resize((int)CompType::TYPES_COUNT);
	}

     
	Scene::~Scene()
	{
		//borrar todos los elementos de la escena

		//NOTA: se asume que se ha hecho un "refresh/flush" en las listas 
		//justo antes de llamar a este metodo 


		//TODO: cambiar borrado para que use la component factory

		//encolamos la destruccion de componentes, esto permite acceder al resto de componentes en onDestroy
		std::vector<vdk_EC::Component*> _deletionList;

		//borrar los componentes
		for (auto& it : _compTypeDataList) {

			for (auto& comp : it.enabledComponents) {

				//si el componente esta activado, llamo al onDisable
                comp.second->onDisable();

				//llamar al onDestroy
                comp.second->onDestroy();

				_deletionList.push_back(comp.second);
				//delete comp.second;
			}

			for (auto& comp : it.disabledComponents) {

				//si el componente esta desactivado, solo se llama a onDestrot

				// llamar al onDestroy
                comp.second->onDestroy();

				_deletionList.push_back(comp.second);
				//delete comp.second;
			}


			//si la escena estaba activa y se borra, se ha hecho un refresh y esta lista esta vacia

			//si la escena estaba solo cargada en memoria, no se ha hecho refresh y todos los componentes estan en esta lista
			for (auto& comp : it.newComponents) {

				//no hace falta llamar al onDisable()/onDestroy(), ya que estos componentes tampoco han ejecutado su awake/start/enable o update...

				//esto tambien nos sirve para gestionar los componentes que se instancien en el onDestroy de otros componentes
				//los objetos seran destruidos , pero sin llamar al onDestroy, por lo que no habra leaks (al menos del motor),
				//si el usuario liberaba memoria en el onDestroy, podria haberlo
				_deletionList.push_back(comp.second);
				//delete comp;
			}
		}

		for (auto c : _deletionList) {
			delete c;
		}

		//borrar GameObjects
		for (auto& it : _gameObjectList) {
			//false para que el gameObject no intente destruir los componentes
			it.second->_alive = false;
			delete it.second;
		}

	}

	//constructor por copia
	Scene::Scene(const Scene& other)
	{
		//inicializar con el numero de tipos a usar
		_compTypeDataList.resize((int)CompType::TYPES_COUNT);

		//copiar el nombre de la escena
		_name = other._name;


		//listas para guardar la informacion de los nuevos elementos creados
		//necesarias para arreglar referencias

		//nuevo UID-> nuevo VDK_Object*
		std::unordered_map<uid_t, VDK_Object*> newObjectsList;

		//antiguo UID -> nuevo UID
		std::unordered_map<uid_t, uid_t> copiedObjectsList;

		//nuevos Component* 
		std::vector<Component*> newComponentsList;


		//copiar los gameObjects de la otra escena
		for (auto& it : other._gameObjectList) {

			//copiamos solo los gameObjects que sean "raiz", es decir,que no tengan padres, para evitar copias repetidas y copiar correctamente la jerarquia

			auto& gameObject = it.second;

			auto transform = gameObject->getComponent<Transform>();

			//solo si tenemos transform y el transform no tiene padre, lo copiamos
			if (transform != nullptr && transform->getParent() == nullptr) {
				instantiate(it.second, nullptr, copiedObjectsList, newObjectsList, newComponentsList);
			}
		}


		//despues de haber creado todos los componentes (y agregarlos a las listas correspondientes)
		//arreglar referencias

		//para cada componente nuevo
		for (auto& comp : newComponentsList) {

			//para cada referencia 
			for (auto& ref : comp->_references) {

				//si la referencia era nullptr no hacemos nada
				if (ref->getVDK_Object() == nullptr) continue;

				//si la referencia era "interna"

				//buscar la referencia en la lista de objetos copiados
				auto it = copiedObjectsList.find(ref->getVDK_Object()->getUID());

				//si existe
				if (it != copiedObjectsList.end()) {

					//setear la referencia, en el nuevo VDK_Object que tenia el nuevo id del VDK_Object original
					ref->setVDK_Object(newObjectsList.find(it->second)->second);
				}


				//sino, no hacemos nada (la referencia es externa)

			}
		}


		//en este punto hemos creado todos los objetos, sus componentes y arreglado las referencias
		//desde fuera se hara flush de las listas y se llamara al awake y start de los componentes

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
		//si no coincide con ninguno es GAMEPLAY
		return CompType::GAMEPLAY;
	}

	Scene::CompTypeData& Scene::getCompTypeData(CompType compType)
	{
		int index = (int)compType;

		return _compTypeDataList[index];
	}

	
#pragma endregion

	VDK_Object* Scene::getVDK_Object(uid_t uid) const
	{
		VDK_Object* obj = nullptr;


		//buscar en los gameObject
		
		auto gameObjectIt = _gameObjectList.find(uid);

		if (gameObjectIt != _gameObjectList.end()) {
			obj = gameObjectIt->second;

			return obj;

		}

		//buscar en los componentes
		for (auto& compList : _compTypeDataList) {

			//asumimmos que el componente solo estara en la lista de newComponents


			auto compIt = compList.newComponents.find(uid);

			if (compIt != compList.newComponents.end()) {
				obj = compIt->second;
				return obj;
			}

		}


		return obj;
	}

	void Scene::setPrefabsScene(Scene* scene)
	{
		_prefabsScene = scene;
	}

	Scene* Scene::getPrefabsScene()
	{
		return _prefabsScene;
	}

	void Scene::setInstantiateScene(Scene* scene)
	{
		_instantiateScene = scene;
	}

	Scene* Scene::getInstantiateScene()
	{
		return _instantiateScene;
	}



	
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
	void Scene::addComponents(componentList& enabled, componentList& disabled, componentList& newComponents)
	{
		for (auto& it : newComponents) {

			auto comp = it.second;

			//solo si se cumplen las 3 esta activo
			if (comp->isEnabled() && comp->_gameObject->isActive() && comp->_gameObject->isActiveInHierarchy()) {

				//agregar a lista de enabled
				auto pair = enabled.insert({ comp->_uid,comp });

				//si el elemento no ha podido ser insertado
				if (!pair.second) {
					throw vdk_Utils::FatalVdkError("Error al settear el id de un Component, ya existia un Component con el mismo id");
				}
				
			}
			else {
				//agregar a lista de disabled
				auto pair = disabled.insert({ comp->_uid,comp });

				//si el elemento no ha podido ser insertado
				if (!pair.second) {
					throw vdk_Utils::FatalVdkError("Error al settear el id de un Component, ya existia un Component con el mismo id");
				}
			}
		}
	}

	//cambia los componentes de lista, NO llama a OnEnable/OnDisable
	void Scene::changeEnableStateComponents(componentList& enabled, componentList& disabled, std::unordered_set<uid_t>& toChangeEnableState)
	{

		for (uid_t id : toChangeEnableState) {

			bool isInEnabledList = false;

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
			else {
				isInEnabledList = true;
					 
			}

			//aqui es seguro que el componente existe
			Component* comp = it->second;

			bool isEnabled = isComponentEnabledInScene(comp);


			//si esta en la lista equivocada,cambiar de lista
			if (isEnabled != isInEnabledList) {

				//quitar de una lista y insertar en la otra
				if (isEnabled) {
					disabled.erase(id);
					
					auto pair = enabled.insert({id,comp});

					//si el elemento no ha podido ser insertado
					if (!pair.second) {
						throw vdk_Utils::FatalVdkError("Error al settear el id de un Component, ya existia un Component con el mismo id");
					}

				}
				else {// disabled
					enabled.erase(id);
					auto pair =  disabled.insert({ id,comp });


					//si el elemento no ha podido ser insertado
					if (!pair.second) {
						throw vdk_Utils::FatalVdkError("Error al settear el id de un Component, ya existia un Component con el mismo id");
					}

				}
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

		/*
		for (auto& comp : gameObject->_components) {

			//quitar todos sus componentes (llamando a onDisable y onDestroy)
			removeComponent(comp.first, gameObject);
		}
		*/
		

		//destruccion de sus componentes
		while (gameObject->_components.size() > 0) {
			auto comp = gameObject->_components.begin();

			//quitar todos sus componentes (llamando a onDisable y onDestroy)
			removeComponent(comp->first, gameObject);
		}


		//destruccion del propio GameObject
		//delete gameObject;
		_gameObjectsToBeDeleted.insert({ gameObject->getUID() });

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

			CompTypeData& compData = getCompTypeData(compType);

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

	//para que sea recursivo, el onEnable/onDisable del transform tiene que hacer llamadas a sus hijos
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

            CompTypeData &compData = getCompTypeData(compType);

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

    VDK_API void Scene::setActiveWithoutOnEnableOnDisable(GameObject *gameObject, bool active)
	{
		//si el gameObject esta muerto, no hacer nada
		if (!gameObject->_alive) return;

		//setActive 
		gameObject->_active = active;

	}


	void Scene::setEnable(Component* comp, bool enabled)
	{
		CompTypeData& compData = getCompTypeData(comp->_myType);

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
		 

		assert(original != nullptr, "no se puede instanciar un GameObject que sea nullptr");

		//copiar el GameObject
		GameObject* copy = new GameObject(*original);

		//asignarle un nuevo UID y limpiar su lista de componentes
		copy->_components.clear();

		//asignar la escena, la asignamos a la escena desde la que se ha llamado al 
		//IMPORTANTE: si se cambia esto, cambiar el constructor por copia de la escena
		copy->_scene = this;


		//insertar el nuevo elemento a la lista
		newObjectsList.insert({ copy->getUID(),copy });

		//insertar el nuevo elemento a la lista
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


			//insertar el nuevo elemento a la lista
			copiedObjectsList.insert({ comp.second->getUID(),compCopy->getUID()});


			//agregar el componente a la lista de objetos de la escena
			CompType compType = compCopy->_myType;

			CompTypeData& compData = getCompTypeData(compType);

			compData.newComponents.insert({ compCopy->getUID() ,compCopy});

			//marcamos el ultimo componente creado porque las referencias ya se han registrado
			UID_Manager::setLastComponentCreated(nullptr);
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


		//agregar el gameObject a la lista de gameObject de la escena

		//de momento lo insertamos directamente
		_gameObjectList.insert({ copy->_uid, copy });


		//devolver el gameObject copiado
		return copy;
	}


	GameObject* Scene::instantiate(GameObject* original)
	{
		//listas para guardar la informacion de los nuevos elementos creados
		//necesarias para arreglar referencias

		//nuevo UID-> nuevo VDK_Object*
		std::unordered_map<uid_t, VDK_Object*> newObjectsList;

		//antiguo UID -> nuevo UID
		std::unordered_map<uid_t, uid_t> copiedObjectsList;

		//nuevos Component* 
		std::vector<Component*> newComponentsList;



		//copiamos el orignal, con padre nullptr
		GameObject* copy = instantiate(original,nullptr,copiedObjectsList, newObjectsList,newComponentsList);


		//despues de haber creado todos los componentes (y agregarlos a las listas correspondientes)
		//ejecutar el awake de todos, y despues ejecutar el start de todos

		//arreglar referencias

		//para cada componente nuevo
		for (auto& comp : newComponentsList) {

			//para cada referencia 
			for (auto& ref : comp->_references) {


				//si la referencia era nullptr no hacemos nada
				if (ref->getVDK_Object() == nullptr) continue;
				
				//si la referencia era "interna"

				//buscar la referencia en la lista de objetos copiados
				auto it = copiedObjectsList.find(ref->getVDK_Object()->getUID());

				//si existe
				if (it != copiedObjectsList.end()) {

					//setear la referencia, en el nuevo VDK_Object que tenia el nuevo id del VDK_Object original
					ref->setVDK_Object(newObjectsList.find(it->second)->second);
				}


				//sino, no hacemos nada (la referencia es externa)

			}
		}

		//llamar a awake de todos los componentes nuevos
		for (auto& comp : newComponentsList) {
			comp->awake();
		}

		//llamar a start de todos los componentes nuevos
		for (auto& comp : newComponentsList) {
			comp->start();
		}


		//devolvemos el objeto nuevo creado
		return copy;
	}

	GameObject* Scene::removeGameOjectFromList(uid_t _uid)
	{
		//buscamos el gameObject en la lista de GameObjects de la escena
		auto gameObjectit = _gameObjectList.find(_uid);
		
		GameObject* gameObject = gameObjectit->second;

		//lo borramos de la lista instantaneamente
		_gameObjectList.erase(gameObjectit);

		//recorremos todos sus componentes
		for (auto& comp : gameObject->_components) {

			//obtenemos el tipo/grupo de componentes al que pertenece este componente
			std::string typeName = comp.first;

			CompType compType = getCompType(typeName);
			uid_t compUID = comp.second->_uid;

			//obtenemos la el CompData al que pertenece el componente
			CompTypeData& compData = getCompTypeData(compType);

			//lo eliminamos de todas las listas posibles de componentes, ya que no pasa nada por eliminar si no esta en la lista
			compData.enabledComponents.erase({ compUID });
			compData.disabledComponents.erase({ compUID });

			//eliminado de la lista newComponents coste O(n)
			auto it = compData.newComponents.find(comp.second->getUID());
			if (it !=  compData.newComponents.end()) {
				compData.newComponents.erase(it);
			}
		}


		//hacerlo recursivo con toda la jerarquia
		
		Transform* transform = gameObject->getComponent<Transform>();

		//si tiene transform
		if (transform != nullptr) {

			for (auto& e : transform->_children) {

				//llamamos al metodo con todos sus hijos
				removeGameOjectFromList(e->getGameObject()->getUID());
			}
		}
			
	
		//devolvemos el puntero al gameObject para poder usarlo despues, solo se devuelve el puntero al padre	
		return gameObject;
	}

	void Scene::addGameOjectToList(GameObject* gameObject)
	{

		//insetamos el gameObject a la lista de gameObjects de la escena
		_gameObjectList.insert({gameObject->getUID(),gameObject});

		//recorremos todos sus componentes
		for (auto& comp : gameObject->_components) {

			std::string typeName = comp.first;

			CompType compType = getCompType(typeName);
			uid_t compUID = comp.second->_uid; 

			//obtenemos el compData del componente
			CompTypeData& compData = getCompTypeData(compType); 

			//si esta enabled globalmente , lo metemos a la lista de enabled
			if (comp.second->_enabled && gameObject->isActive() && gameObject->isActiveInHierarchy()) {
				compData.enabledComponents.insert({compUID,comp.second});
			}
			else { //sino, lo metemos a la lista de disabled
				compData.disabledComponents.insert({compUID,comp.second});
			}

			comp.second->onSceneChange(this);

		}



		//hacerlo recursivo con toda la jerarquia

		Transform* transform = gameObject->getComponent<Transform>();
		
		//si tiene transform
		if (transform != nullptr) {

			for (auto& e : transform->_children) {
				//llamamos al metodo con todos sus hijos
				addGameOjectToList(e->getGameObject());
			}
		}

	}


#pragma endregion


#pragma region Metodos de inicializacion

	void Scene::setGameObjectId(GameObject* gameObject, uid_t id) {

		if (!gameObject->_alive) return;

		auto it = _gameObjectList.find(gameObject->_uid);

		//lo sacamos de la lista para meterlo con el nuevo uid

		if (it != _gameObjectList.end()) {

			//solo lo borramos si era nuestro propio objeto
			if (it->second == gameObject) {

				_gameObjectList.erase(it);
			}

		}
		gameObject->_uid = id;
		auto pair = _gameObjectList.insert({ gameObject->_uid,gameObject });

		//si el elemento no ha podido ser insertado
		if (!pair.second) {

			//eliminamos la memoria del gameObject que ibamos a insertar
			gameObject->_alive = false;
			delete gameObject;
			
			throw vdk_Utils::FatalVdkError("Error al settear el id de un GameObject, ya existia un GameObject con el mismo id");
		}
	}

	//este metodo solo se llama desde el creador de escenas,inmediatamente despues de crear el componente
	void Scene::setComponentId(Component* comp, uid_t id) {
		
		CompType type = comp->_myType;

		auto& compData = getCompTypeData(type);

		auto& list = compData.newComponents;

		auto it = list.find(comp->_uid);

		//lo sacamos de la lista para meterlo con el nuevo uid

		if (it != list.end()) {

			//solo lo borramos si era el componente indicado
			if (it->second == comp) {

				list.erase(it);
			}

		}

		comp->_uid = id;
		auto pair = list.insert({ comp->_uid,comp });

		//si el elemento no ha podido ser insertado
		if (!pair.second) {

			//eliminamos la memoria del componente que ibamos a insertar
			delete comp;

			throw vdk_Utils::FatalVdkError("Error al settear el id de un Component, ya existia un Component con el mismo id");
		}


	}

	void Scene::setGameObjectName(GameObject* gameObject, std::string name)
	{
		gameObject->_name = name;
	}

	void Scene::initComponent(std::unordered_map<std::string, SerializedObject> const& map, Component* component)
	{
		try
		{
			component->initSerializedFields(map);
		}
		catch (vdk_Utils::VdkException& e)
		{
			throw;
		}
	}

	void Scene::reasingGameObjectId(GameObject* gameObject)
	{
		auto newUID = UID_Manager::getUID();

		setGameObjectId(gameObject, newUID);
	}

	void Scene::reasingComponentId(Component* comp)
	{
		auto newUID = UID_Manager::getUID();

		setComponentId(comp, newUID);
	}

	void Scene::clearGameObjectsList()
	{
		_gameObjectList.clear();
	}

	void Scene::clearComponentsLists()
	{
		for (auto& it : _compTypeDataList) {
			it.newComponents.clear();
		}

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

			vdk_debug::warning(vdk_debug::getLoc(), "No es posible agregar componente, ya existe un componente {} asociado al objeto", typeName);

			return nullptr;
		}
		//si el componente no estaba en la lista del gameObject

		//IMPORTANTE: crear el componente usando la factory
		Component* newComponent =  ComponentFactory::getInstance()->createComponent(typeName);

		if (newComponent == nullptr) {
			throw vdk_Utils::VdkException( std::string("No se encontro el tipo "+typeName).c_str() );
		}

		//marcamos el ultimo componente creado porque las referencias ya se han registrado
		UID_Manager::setLastComponentCreated(nullptr);

		CompType compType = getCompType(typeName);

		newComponent->_gameObject = gameObject;
		newComponent->_myType = compType;

		//agregar el componente a la lista de componentes de la entidad 
		//despues de addComponent se espera que getComponent devuelva el componente

		gameObject->_components.insert({typeName,newComponent });

		//agregar el componente a lista de new components

		CompTypeData& compData = getCompTypeData(compType);

		compData.newComponents.insert({newComponent->getUID() ,newComponent });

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
			
			CompTypeData& compData = getCompTypeData(compType);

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
		else {
			//si el componente no esta en la lista, no hacemos nada
			vdk_debug::warning(vdk_debug::getLoc(), "No es posible quitar componente, no existe un componente {} asociado al objeto", typeName);

		}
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
