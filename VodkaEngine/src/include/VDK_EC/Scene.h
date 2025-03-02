#pragma once

#ifndef SCENE_H
#define SCENE_H

//incluir macros de exportacion/importacion
#include "Defs.h"


//para el orden in layer
#include <map>

//para las listas de componentes
#include <unordered_map>

#include <set>

#include <variant>

#include "GameObject.h"
#include "Component.h"

namespace vdk_EC {




VDK_API class Scene {


public:

	//deben ser privados para gestionarse solo con loadScene y unloadScene
	Scene();
	~Scene();


	//para las listas de componentes usamos un hashmap id -> componente
	//asi podemos buscar los componentes en O(1) para eliminarlos y cambiarlos de lista
	//los recorridos siguen siendo O(n)
	//nos ahorramos tener que buscar que entidades tienen que componentes en cada frame
	using componentList = std::unordered_map<uid_t, Component*>;


	//tipos de componentes, para agruparlos segun intereses
	enum class CompType : uint8_t
	{
		PHYSICS, RENDER, UI, UPDATE //IMPORTANTE: usamos UPDATE como indice de cuantos genericos hay, cuidado si se agregan mas tipos
	};

	//nombres especificos de los componentes, si no es cualquiera de estos, se considera que pertenece a UPDATE
	std::vector<std::set<std::string>> compNames = {
		{"class vdk_physics::Rigidbody"},//PHYSICS
		{"class vdk_render::Mesh3D","class vdk_render::Animator"},//RENDER
		{"class vdk_UI::Button"},//UI
		//else : UPDATE
	};

	//obtener el tipo/grupo de componente al que pertence, a partir de la propia clase
	template<typename T>
	CompType getCompType() {

		auto name = typeid(T).name();
		return getCompType(name);
	}

	//obtener el tipo/grupo de componente al que pertence, a partir de un string
	CompType getCompType(std::string name);

	//informacion asociada a un tipo de componentes (varias listas y colas para hacer refresh)
	struct CompDataGeneric {

		//lista de componentes actuales en la escena (activos e inativos)
		componentList enabledComponents;
		componentList disabledComponents;
		
		//componentes que se deben eliminar este frame
		// pair UID/type name, ya que necesitamos el typeName para hacer el delete
		std::vector<std::pair<uid_t,std::string>> toBeDeleted;

		//componentes que se deben añadir este frame
		std::vector<Component*> newComponents;

		//colas de activar/desactivar componentes, necesarias pq no se puede modificar la lista mientras la recorremos
		std::vector<uid_t> toEnableComponents;
		std::vector<uid_t> toDisableComponents;
	};




	//informacion asociada a los componentes de la UI
	//caso especial porque tienen que estar ordenados por su layer
	struct CompDataUI
	{
		//lista de componentes actuales en la escena (activos e inativos)
		std::map<ui_layer_t, componentList> enabledComponents;
		std::map<ui_layer_t, componentList> disabledComponents;


		//componentes que se deben eliminar este frame
		std::vector<std::pair<uid_t, std::string>>  toBeDeleted;

		//componentes que se deben añadir este frames, en el momento de añadir se consultara su layer
		std::vector<Component*> newComponents;

		//colas de activar/desactivar componentes, necesarias pq no se puede modificar la lista mientras la recorremos
		std::vector<uid_t> toEnableComponents;
		std::vector<uid_t> toDisableComponents;
	};

	//lista para componentes PHYSICS,RENDER,UPDATE
	std::vector<CompDataGeneric> _compDataGenericList;

	//data para los elementos de la UI
	CompDataUI _compDataUI;

	//lista de gameObjects actuales (necesaria para find(name) entre otros )
	std::unordered_map<uid_t, GameObject*> _gameObjectList;

	/*
	
	EXPLICACION de para que queremos las listas de componentes en cada caso

	layer / componentList
	int es la layer, para cada layer, hay una lista de componentes
	conocer rapidamente cuales son los ui components
	renderizarlos en orden de layer


	conocer que elementos tienen rigidbody
	los elementos que tienen rigidbody, deben actualizar su posicion en la escena de fisicas antes de llamar a la simulacion

	conocer que elementos tienen render
	los elementos de render tendran que llamar al render una sola vez y en un momento determinado


	el resto de componentes, llama a su update,lateupdate, fixed update... constantemente
	*/


	//problemas:
	//- duplicacion de listas (scenes y GameObjects)
	//- eliminacion de los componentes de ambas listas -> lo solucionamos con uids


	//metodos de gestion de listas de componentes
	//delete elements
	//add elements
	//gestion de enable/disable llamando a OnEnable y OnDisable


	/*
	encolar awake
	llamadas a initSerializedFiedls
	diferencia entre instanciar desde escena / instanciar una referencia / instanciar un prefab
	lista de prefabs global?

	gestion de referencias
	destroy (invalidar referencias?)
	gestion de agregar y destruir al instanciar/destruir objetos
	gestion de layers de UI
	
	*/



	//deberia ser privada
	//declada aqui porque es inline
	inline GameObject* createGameObject() {

		GameObject* newGameObject = new GameObject();

		newGameObject->_scene = this;//IMPORTANTE, cambiar esto por active scene (variable estatica?)

		//de momento lo insertamos directamente
		_gameObjectList.insert({ newGameObject->_uid, newGameObject });
		
		
		return newGameObject;
	}

private:

	void destroyGameObject(GameObject* gameObject);
	void setActive(GameObject* gameObject, bool b);


	//lo llama el cargador de escenas despues de crear todas las entidades
	void initSerializedFields();


	void deleteComponents(componentList& enabled, componentList& disabled,
		std::vector<std::pair<uid_t, std::string>>& toBeDeleted);

	void addComponents(componentList& enabled, componentList& disabled,
		std::vector<Component*> newComponents);

	void enableComponents(componentList& enabled, componentList& disabled,
		std::vector<uid_t> toEnableComponents);

	void disableComponents(componentList& enabled, componentList& disabled,
		std::vector<uid_t> toDisableComponents);

	void swapComponentsInList(componentList& dest, componentList& source,
		std::vector<uid_t> toSwapComponents);

	
	//templates de componentes

	template<typename T, typename ...Ts>
	T* addComponent(GameObject* gameObject,bool init, Ts &&... args) {
		
		auto& list = gameObject->_components;
		auto comp = list.find(typeid(T).name());

		//si el componente esta en la lista
		if (comp != list.end()) {
			
			//si el componente ya esta en la lista devolvemos nullptr, y no hacemos nada
			//si el usuario quiere agregar un nuevo componente del mismo tipo , debe hacer remove y despues add
			//de esta manera es consciente de cuando se esta eliminando un componente 
			// y tambien responsable de llamadas a OnDestroy
			return nullptr;
		}
		//si el componente no estaba en la lista del gameObject

		//crear el componente con su constructora y argumentos
		Component* newComponent = new T(std::forward<Ts>(args)...);

		newComponent->_gameObject = gameObject;

		//agregar el componente a la lista de componentes de la entidad 
		//despues de addComponent se espera que getComponent devuelva el componente

		gameObject->_components.insert({typeid(T).name(),newComponent });

		//agregar el componente a lista de new components
		CompType compType = getCompType<T>();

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
		return static_cast<T*>(newComponent);
	}

	template<typename T>
	inline void removeComponent(GameObject* gameObject) {
		
		auto& list = gameObject->_components;
		std::string typeName = typeid(T).name();
		auto comp = list.find(typeName);

		//si el componente esta en la lista
		if (comp != list.end()) {

			//obtenemos el tipo/grupo de componentes al que pertenece este componente
			CompType compType = getCompType<T>();
			uid_t compUID = comp->second->_uid;

			if (compType == CompType::UI) {
				//agregar a lista de toBeDeleted de UI
				_compDataUI.toBeDeleted.push_back({ compUID, typeName });
			}
			else {

				int index = compType == CompType::UPDATE ? _compDataGenericList.size() - 1 : (int)compType;

				//agregar a lista de toBeDeleted de componentes de su grupo correspondiente
				_compDataGenericList[index].toBeDeleted.push_back({ compUID, typeName });
			}

			//se quita de la lista de componentes de la entidad
			//despues de hacer removeComponent se espera que getComponent devuelva nullptr
			gameObject->_components.erase(comp);

			//se ejecuta su onDisable y onDestroy
			comp->second->onDisable();
			comp->second->onDestroy();

			//se marca el componente como muerto
			comp->second->_alive = false;

		}

		//si el componente no esta en la lista, no hacemos nada

	}

	template<typename T>
	inline T* getComponent(GameObject* gameObject) {

		auto& list = gameObject->_components;
		auto comp = list.find(typeid(T).name());
		return comp != list.end() ? static_cast<T*>(comp->second) : nullptr;
	}

	template<typename T>
	inline bool hasComponent(const GameObject*  gameObject) const {

		auto& list = gameObject->_components;
		auto comp = list.find(typeid(T).name());
		return comp != list.end();
	}


	//versiones con string en lugar de templates, se pueden declarar en el cpp


	//este metodo solo lo deberia llamar el SceneLoader
	Component* addComponent(std::string const& typeName, GameObject* gameObject, std::unordered_map<std::string, SerializedObject> map);
	
	
	Component* addComponent(std::string const& typeName, GameObject* gameObject,bool init);

	void removeComponent(std::string const& typeName, GameObject* gameObject);

	Component* getComponent(std::string const& typeName, GameObject* gameObject);

	bool hasComponent(std::string const& typeName,const GameObject* gameObject) const;


	// TODO: friend SceneLoader class
	friend GameObject;

};



//templates del GameObject, llaman a las templates del scene

template<typename T, typename ...Ts>
inline T* GameObject::addComponent(Ts &&... args) {
	return _scene->addComponent<T>(this,true, std::forward<Ts>(args)...);
}
template<typename T>
inline void GameObject::removeComponent() {
	_scene->removeComponent<T>(this);
}
template<typename T>
inline T* GameObject::getComponent() {
	return _scene->getComponent<T>(this);
}

template<typename T>
inline bool GameObject::hasComponent() const{
	return _scene->hasComponent<T>(this);
}

//versiones usando strings
inline Component* GameObject::addComponent(std::string const& typeName)
{
	return _scene->addComponent(typeName, this,true);
}
inline void GameObject::removeComponent(std::string const& typeName)
{
	_scene->removeComponent(typeName, this);
}
inline Component* GameObject::getComponent(std::string const& typeName)
{
	return _scene->getComponent(typeName, this);
}
inline bool GameObject::hasComponent(std::string const& typeName) const
{
	return _scene->hasComponent(typeName, this);
}

inline void GameObject::Destroy()
{
	_scene->destroyGameObject(this);
}

inline void GameObject::setActive(bool b)
{
	_scene->setActive(this, b);
}






}


/*

addComponent() serializedObject (solo carga de escenas) 
addComponent() template/string (desaconsejado)
Instantiate(gameObject) referencia/prefab (crear objetos en runtime)

addEntity() (desaconsejado), probablemente se prohiba
Instantitate(gameObject), addEntity(), 

0:	
	se crean todos los objetos primero (sin ejecutar awake), guardando los serializedObjects
	se hace una segunda pasada inicializando todas las referencias (sin ejecutar awake)
	se hace otra pasada ejecutando awake,start y onEnable, (puede ser al frame siguiente)

1:
	se crea el objeto
	como no tiene referencias, no se asigna ninguna
	se ejecuta su awake y start
	
2:	
	se crea el objeto referenciado y todos sus hijos
	se ejecuta el constructor por copia del GameObject,de sus Componentes y recursivamente con sus hijos
	las referencias que esten registradas se actualizan 
	(si son internas tienen su valor nuevo, si son externas mantienen el valor original)
	las referencias que no esten registradas tienen el valor indicado por el constructor por copia

	se ejecuta el awake,start y onEnable





*/








#endif // !SCENE_H





