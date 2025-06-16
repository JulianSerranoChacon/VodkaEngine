#pragma once

#ifndef SCENE_H
#define SCENE_H

//incluir macros de exportacion/importacion
#include "Defs.h"



//para las listas de componentes
#include <unordered_map>

#include <set>

#include <unordered_set>

#include <variant>
#include <optional>

//para usar typeid()
#include <typeinfo>

#include "GameObject.h"
#include "Component.h"

#include "VDK_Debug/DebugMain.h"

namespace vdk_scene_loader {
	class SceneCreator;
}

namespace vdk_core {
class EngineCore;
}

namespace vdk_EC {


class Transform;

/**
* @class Scene
* @brief clase que gestiona una escena de juego
* 
* Se encarga de almanecenar las listas de componentes y de entidades,
* asi como de llamar a los metodo inmediatos de los componentes como por ejemplo
* onEnable/onDisable , onDestroy, awake, start ...
* No realiza ninguna llamada a update, lateUpdate o fixedUpdate
*/
VDK_API class Scene {

public:

	/**
	* @brief devuelve el nombre de la escena, si es nullopt significa que la escena es _persistentScene
	*/
	VDK_API inline std::optional<std::string> getName() const { return _name; }


private:

	//deben ser privados para gestionarse solo con loadScene y unloadScene

	//constructor y destructor
	VDK_API Scene();
	VDK_API ~Scene();



	//para copiar las escenas cargadas, usamos el instantiate privado que rellena listas y despues inicializamos en orden todos los componentes nuevos
	//deja los GameObject en la lista de _gameObjectsList y los componentes en la lista de _newComponents
	VDK_API Scene(const Scene& other);

	/*
	EXPLICACION de para que queremos las listas de componentes en cada caso

	UI
		layer / componentList
		int es la layer, para cada layer, hay una lista de componentes
		conocer rapidamente cuales son los ui components
		renderizarlos en orden de layer

	PHYSICS
		conocer que elementos tienen rigidbody
		los elementos que tienen rigidbody, deben actualizar su posicion en la 
		escena de fisicas antes de llamar a la simulacion

	RENDER
		conocer que elementos tienen render
		los elementos de render tendran que llamar al render una sola vez y en un momento determinado

	GAMEPLAY
		el resto de componentes, llama a su update,lateupdate, fixed update... constantemente (en el bucle de juego)
	*/


private:

#pragma region Definiciones internas 

	//para las listas de componentes usamos un hashmap id -> componente
	//asi podemos buscar los componentes en O(1) para eliminarlos y cambiarlos de lista
	//los recorridos siguen siendo O(n)
	//nos ahorramos tener que buscar que entidades tienen que componentes en cada frame
	using componentList = std::unordered_map<uid_t, Component*>;
	
	
	/**
	* @brief nombres especificos de los componentes, si no es cualquiera de estos, se considera que pertenece a GAMEPLAY
	* 
	* Esta lista debe ser rellenada con los nombres exactos devueltos por typeid(T).name() de los componentes
	* de los modulos correspondientes del motor
	*/
	std::vector<std::set<std::string>> compNames = {
		{"class vdk_physics::RigidBody", "class vdk_physics::Collider"},//PHYSICS
		{"class vdk_render::RenderObject","class vdk_render::LightComponent", "class vdk_render::CameraComponent"},//RENDER
		{"class vdk_UI::Button"},//UI
		//else : GAMEPLAY
	};

	/**
	* @brief contiene los TADs necesarios para la gestion completa de un tipo de componente,
	* 
	* lista de componentes activos, inactivos, lista de componentes a agregar y a eliminar y lista de componentes
	* que van a cambiar su estado de activacion
	*/
	VDK_API struct CompTypeData {

		//lista de componentes actuales en la escena (activos e inativos)
		componentList enabledComponents;
		componentList disabledComponents;

		//componentes que se deben eliminar este frame
		//pair UID/type name, ya que necesitamos el typeName para hacer el delete (usando la factory)
		std::vector<std::pair<uid_t, std::string>> toBeDeleted;

		//componentes que se deben agregar este frame
		componentList newComponents;

		//lista de objetos que han (potencialmente), cambiado su estado de enable/disable
		//al final del frame se recorre la lista garantizando que pertenecen a la lista correspondiente
		std::unordered_set<uid_t> toChangeEnableState;
	};

#pragma endregion


#pragma region Metodos


#pragma region Gestion de metodos GameObject/Component 

	//estos metodos deben implementarse en el Scene ya que Scene se encarga de llamar a 
	//onDestroy,onDisable, onEnable,onDisable y ademas tiene que cambiar los componentes de listas adecuadamente


	//GameObject

	//agrega el GameObject directamente a la lista de gameObjets (se puede hacer ya que no la recorremos en ningun momento) 
	VDK_API GameObject* addGameObject();

	//destruye el gameObject inmediatamente (no estamos recorriendo su lista), destruye todos sus componentes
	VDK_API void destroyGameObject(GameObject* gameObject);

	VDK_API void setActive(GameObject* gameObject, bool active);
	VDK_API  void setActiveInHierarchy(GameObject *gameObject, bool active);

	VDK_API void setActiveWithoutOnEnableOnDisable(GameObject* gameObject, bool active);

	//Component

	VDK_API void setEnable(Component* comp, bool enabled);
	
	VDK_API void setEnableWithoutOnEnableOnDisable(Component* comp, bool enabled);


	//instanciacion de GameObjects 

	/**
	* @brief metodo recursivo que instancia un GameObject y todos sus hijos
	* 
	* Rellena varias listas para gestionar las referencias de dichos objetos
	* Se usa tambien en el constructor por copia de la escena
	* 
	*/
	VDK_API GameObject* instantiate(
		GameObject* original, Transform* copyParent,
		std::unordered_map<uid_t, uid_t>& copiedObjectsList,
		std::unordered_map<uid_t, VDK_Object*>& newObjectsList,
		std::vector<Component*>& newComponentsList );

	/**
	* @brief metodo expuesto al usuario que instancia un GameObject y todos sus hijos
	* 
	* Llama al metodo recursivo instantiate
	*/
	VDK_API GameObject* instantiate(GameObject* original);

	//instantiate en una posicion y rotacion  
	// 
	//GameObject* instantiate(GameObject* original, Vecktor position, Katernion rotation);



	/**
	* @brief quita un GameObject de la lista de GameObject de la escena, sin borrar su memoria
	* 
	* Ademas de quitar el GameObject, quita todos sus componentes de las respectivas listas instantaneamente,
	* y repite el mismo proceso por todos los hijos del GameObject.
	* Este metodo esta pensado para ser llamado unicamente desde en EngineCore y para cambiar objetos entre escenas
	*/
	VDK_API GameObject* removeGameOjectFromList(uid_t _uid);


	/**
	* @brief agrega un GameObject a la lista de GameObject de la escena, sin crear memoria nueva, y llama al onSceneChange
	*
	* Ademas de agregar el GameObject, agrega todos sus componentes a las respectivas listas,y repite
	* el mismo proceso con todos los hijos del GameObject.
	* Este metodo esta pensado para ser llamado unicamente desde en EngineCore y para cambiar objetos entre escenas
	* Tambien se encarga de llamar al onSceneChange de los Component del GameObject
	*/
	VDK_API void addGameOjectToList(GameObject* gameObject);




#pragma endregion

#pragma region Metodos de inicializacion

	//metodos que se llaman en la inicializacion, principalmente en la carga de escenas

	//Set ID
	VDK_API void setGameObjectId(GameObject* gameObject, uid_t id);

	VDK_API void setComponentId(Component* comp, uid_t id);

	VDK_API void setGameObjectName(GameObject* gameObject,std::string name);


	//inicializar los campos serializados de un componente
	VDK_API void initComponent(std::unordered_map<std::string, SerializedObject> const& map, Component* component);


	VDK_API void reasingGameObjectId(GameObject* gameObject);
	VDK_API void reasingComponentId(Component* comp);


	VDK_API void clearGameObjectsList();
	VDK_API void clearComponentsLists();

#pragma endregion


#pragma region Gestion de listas de componentes

	//solo quita de la lista correspondiente el objeto, y lo destruye, NO llama a onDestroy/onDisable
	VDK_API void deleteComponents(componentList& enabled, componentList& disabled,
		std::vector<std::pair<uid_t, std::string>>& toBeDeleted);

	//solo agrega el componente a su lista correspondiente, para que entre al bucle de juego, NO llama a awake,start o onEnable
	VDK_API void addComponents(componentList& enabled, componentList& disabled,
		componentList& newComponents);

	//cambia los componentes de lista, NO llama a OnEnable/OnDisable
	VDK_API void changeEnableStateComponents(componentList& enabled, componentList& disabled,
		std::unordered_set<uid_t>& toChangeEnableState);

	
	//Metodo auxiliar

	//devuelve true si el componente esta activo en la escena
	//el componente esta enabled, su gameObject esta activo, y su gameObject esta activo en la jerarqu�a
	inline bool isComponentEnabledInScene(Component* comp)
	{
		return comp->_enabled && comp->_gameObject->_active && comp->_gameObject->_activeInHierarchy;
	}


#pragma endregion

	
#pragma region GameObject add/remove/get/has component

	//versiones con template, implementadas en el .h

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

			vdk_debug::warning(std::string( "No es posible agregar componente, ya existe un componente ") +
				std::string(typeid(T).name()) +
				std::string(" asociado al objeto")
			);


			return nullptr;
		}
		//si el componente no estaba en la lista del gameObject

		//crear el componente con su constructora y argumentos
		Component* newComponent = new T(std::forward<Ts>(args)...);

		//marcamos el ultimo componente creado porque las referencias ya se han registrado
		UID_Manager::setLastComponentCreated(nullptr);
		
		

		CompType compType = getCompType<T>();

		newComponent->_gameObject = gameObject;

		newComponent->_myType = compType;

		//agregar el componente a la lista de componentes de la entidad 
		//despues de addComponent se espera que getCompondent devuelva el componente

		gameObject->_components.insert({typeid(T).name(),newComponent });

		//agregar el componente a lista de new components

		CompTypeData& compData = getCompTypeData(compType);

		compData.newComponents.insert({ newComponent->getUID() , newComponent});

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
			vdk_debug::warning(
				std::string( "No es posible quitar componente, no existe un componente ") +
				typeName +
				std::string(" asociado al objeto"));

		}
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

	//versiones con string en lugar de templates, implementadas en el cpp
	
	VDK_API Component* addComponent(std::string const& typeName, GameObject* gameObject,bool init);

	void removeComponent(std::string const& typeName, GameObject* gameObject);

	Component* getComponent(std::string const& typeName, GameObject* gameObject);

	bool hasComponent(std::string const& typeName, const GameObject* gameObject) const;


#pragma endregion


#pragma region Metodos auxiliares compType/compData

	//obtener el tipo/grupo de componente al que pertence, a partir de la propia clase
	template<typename T>
	CompType getCompType() {

		auto name = typeid(T).name();
		return getCompType(name);
	}

	//obtener el tipo/grupo de componente al que pertence, a partir de un string
	VDK_API CompType getCompType(std::string name);

	VDK_API CompTypeData& getCompTypeData(CompType compType);

#pragma endregion


	VDK_API VDK_Object* getVDK_Object(uid_t uid) const;


	//getters y setters variable estatica 

	
	VDK_API static void setPrefabsScene(Scene* scene);
	VDK_API static Scene* getPrefabsScene();

	VDK_API static void setInstantiateScene(Scene* scene);
	VDK_API static Scene* getInstantiateScene();

private:

#pragma endregion


#pragma region Variables 

	//lista para componentes PHYSICS,RENDER,UI,GAMEPLAY
	std::vector<CompTypeData> _compTypeDataList;

	//lista de gameObjects actuales (necesaria para find(name) entre otros )
	std::unordered_map<uid_t, GameObject*> _gameObjectList;


	std::set<uid_t> _gameObjectsToBeDeleted;

	//nombre de la escena, necesario para la gestion de carga y descarga de escenas, si es std::nullopt, es la escena _persistentScene
	//los prefabs se guardan en una escena, que tiene como nombre el nombre del fichero de los prefabs, asi que no se puede usar ese nombre para otras escenas
	std::optional<std::string> _name;


	//escena de prefabs, se trata como una variable estatica, para facilitar su acceso desde el modulo EC y los metodos de inicializacion de referecencias
	static Scene* _prefabsScene;

	// escena en la que se esta instanciando el objeto actual
	static Scene* _instantiateScene;


#pragma endregion


#pragma region Clases friend

	//CLASES FRIEND


	//para que pueda buscar los objetos 
	friend Serializable;
	
	
	//para llamar a add/remove/get/has component
	friend GameObject;
	
	//para que pueda llamar a enable 
	friend Component;
	
	friend vdk_core::EngineCore;
	
public:

	//para que pueda llamar a addComponent y a createGameObject
	friend class vdk_scene_loader::SceneCreator;


#pragma endregion

}; //end class Scene


#pragma region Metodos de GameObject y Component 


#pragma region GameObject add/remove/get/has component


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




#pragma endregion


#pragma region  Component add/remove/get/has component

template<typename T, typename ...Ts>
inline T* Component::addComponent(Ts &&... args) {
	return _gameObject->_scene->addComponent<T>(_gameObject, true, std::forward<Ts>(args)...);
}

template<typename T>
inline void Component::removeComponent() {
	_gameObject->_scene->removeComponent<T>(_gameObject);
}

template<typename T>
T* Component::getComponent() {
	return _gameObject->_scene->getComponent<T>(_gameObject);
}

template<typename T>
inline bool Component::hasComponent() const {
	return _gameObject->_scene->hasComponent<T>(_gameObject);
}

//versiones usando strings
inline Component* Component::addComponent(std::string const& typeName)
{
	return _gameObject->_scene->addComponent(typeName, _gameObject,true);
}

inline void Component::removeComponent(std::string const& typeName)
{
	_gameObject->_scene->removeComponent(typeName, _gameObject);
}

inline Component* Component::getComponent(std::string const& typeName)
{
	return _gameObject->_scene->getComponent(typeName, _gameObject);
}

inline bool Component::hasComponent(std::string const& typeName) const
{
	return _gameObject->_scene->hasComponent(typeName, _gameObject);
}




#pragma endregion



#pragma region GameObject destroy/setActive

inline void GameObject::Destroy()
{
	_scene->destroyGameObject(this);
}

inline void GameObject::setActive(bool b)
{
	_scene->setActive(this, b);
	
}


inline void GameObject::setActiveInHierarchy(bool b)
{
    _scene->setActiveInHierarchy(this, b);
}


#pragma endregion


#pragma region Component setEnabled/changeLayer

inline void Component::setEnabled(bool b)
{
	_gameObject->_scene->setEnable(this, b);
}

inline GameObject* Component::instantiate(GameObject* original)
{
	//IMPORTANTE: antes de instanciar seteamos la escena de instantiate en la escena a la que pertenece el objeto que esta llamando al instantiate
	Scene::setInstantiateScene(_gameObject->_scene);

	return _gameObject->_scene->instantiate(original);
}


#pragma endregion


#pragma endregion



} //end namespace vdk_EC


/* situaciones de creacion de GameObjects y Component

Situaciones comunes:
	0: addComponent() serializedObject (solo carga de escenas) 
	1: addComponent() template/string (desaconsejado)
	2: Instantiate(gameObject) referencia/prefab (crear objetos en runtime)

Otros:
	addEntity() (desaconsejado), probablemente se prohiba

0:	
	se crean todos los objetos primero (sin ejecutar awake), guardando los serializedObjects
	se hace una segunda pasada inicializando todas las referencias (sin ejecutar awake)
	se hace otra pasada ejecutando awake,start y onEnable, (puede ser al frame siguiente)
	
	Todas las pasadas las ejecuta el sceneLoader el scene solo guarda los componentes 
	como si se hubiera hecho un addComponent por template/string, y empezara a ejecutarlos el siguiente frame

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





