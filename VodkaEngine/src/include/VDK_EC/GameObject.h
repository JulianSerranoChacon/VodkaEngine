#pragma once

#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

//necesarios para la lista de componentes
#include <unordered_map>
#include <string>


//incluir macros de exportacion/importacion
#include "Defs.h"

#include "VDK_Object.h"

namespace vdk_core {

class EngineCore;

}

namespace vdk_EC {


//forward declaration
class Scene;
class Component;


//importante: final, ya que no queremos que se herede de esta clase

/**
* @class GameObject
* @brief Clase que actua como contenedor de componentes
*/
VDK_API class GameObject final : public VDK_Object {

public:

	/**
	* @brief devuelve un vector con todos los componentes que pertenecen a este GameObject
	* 
	* coste: O(n) siendo n el numero de componentes en el GameObject
	*/
	VDK_API std::vector<Component*> getAllComponents();


	//TEMPLATES PARA COMPONENTES
	//Se declaran en el scene.h ya que ahi se gestiona las listas de componentes
	//se declaran inline ya que son bastante sencillos

	/**
	* @brief agrega un componente al GameObject , llama a awake() y start() del componente
	*/
	template<typename T, typename ...Ts>
	inline T* addComponent(Ts &&... args);

	/**
	* @brief quita un componente del GameObject, llama a onDisable() y onDestroy() del componente
	*/
	template<typename T>
	inline void removeComponent();

	/**
	* @brief devuelve el puntero al componente si el GameObject lo tiene, nullptr en otro caso
	*/
	template<typename T>
	inline T* getComponent();

	/**
	* @brief devuelve true si el GameObject tiene el componente, false en otro caso
	*/
	template<typename T>
	inline bool hasComponent() const;

	//versiones con string en lugar de templates
	//declarados en el scene.h para poder usar inline

	/**
	* @brief agrega un componente al GameObject , llama a awake() y start() del componente
	*/
	inline Component* addComponent(std::string const& typeName);

	/**
	* @brief quita un componente del GameObject, llama a onDisable() y onDestroy() del componente
	*/
	inline void removeComponent(std::string const& typeName);

	/**
	* @brief devuelve el puntero al componente si el GameObject lo tiene, nullptr en otro caso
	*/
	inline Component* getComponent(std::string const& typeName);

	/**
	* @brief devuelve true si el GameObject tiene el componente, false en otro caso
	*/
	inline bool hasComponent(std::string const& typeName) const;

	

	/// LIFE
	//se implementa en el cpp (agregarse a la lista del scene)
	
	/**
	* @brief destruye el GameObject 
	* 
	* Destruye todos los componentes del GameObject
	* Destruye todos los GameObject hijos de este (si los tiene)
	*/
	inline void Destroy();
	inline bool isAlive() const { return _alive; }

	/// ACTIVE
	//se declara en el scene ya que puede afectar el OnEnable de los componentes

	/**
	* @brief cambia el estado de activacion del GameObject
	* 
	* Puede llamar a onEnable()/onDisable() de sus componentes
	* Cambia el estado de activacion de los hijos de este GameObject (si los tiene)
	*/
	inline void setActive(bool b);

	/**
    * @brief cambia el estado de activacion en jerarqu�a del GameObject
    *
    * Puede llamar a onEnable()/onDisable() de sus componentes
    * Cambia el estado de activacion en jerarqu�a de los hijos de este GameObject (si los tiene)
    */
	inline void setActiveInHierarchy(bool b);

	/**
	* @brief devuelve si el objeto esta activado (sin tener en cuenta la jerarquia)
	*/
	inline bool isActive() const { return _active; }

	/**
	* @brief devuelve si el objeto esta activado en la jerarquia (sin tener en cuenta el propio objeto)
	*/
	inline bool isActiveInHierarchy() const { return _activeInHierarchy; }


	inline const Scene* getScene() const {
		return _scene;
	}

	inline std::string getName() const {
		return _name;
	}

	/**
	* @brief devuelve el GameObject correspondiente al id indicado en la misma escena del GameObject actual
	*/
	VDK_API GameObject *const findObjectByUid(uid_t id) const;

    private:

	//constructor y destructor privados para que solo el scene los pueda crear y destruir

	//vacio, no inicializa nada
	GameObject() {};

	//llama a un destroy de scene, que hace una destruccion optimizada 
	VDK_API virtual ~GameObject();

	//constructor por copia
	GameObject(const GameObject& other)
		: 
		_scene(nullptr),//se debera asignar desde fuera
		_activeInHierarchy(other._activeInHierarchy),
		_active(other._active),
		_alive(other._alive),
		_name(other._name) //NOTA: usamos el mismo nombre, se podria cambiara para agregarle el sufijo (1)

	{}


	//lista de componentes del GameObject
	//usamos hash map, porque no importa el orden, tenemos accesos O(1) y recorridos O(n)
	//string es el nombre del componente 
	std::unordered_map<std::string, Component*> _components;

	//escena a la que pertenece el objeto
	Scene* _scene = nullptr;

	//nombre del GameObject
	std::string _name;

	//alive para eliminar el objeto, active solo lo desactiva en la escena
	//por defecto los inicializamos con true
	bool _alive = true;
	bool _active = true;

	bool _activeInHierarchy = true;
public:

	//solo scene puede acceder a sus metodos y atributos privados
	friend Scene;


	//para que pueda acceder a _scene
	friend Component;

	friend vdk_core::EngineCore;

};




}






#endif // !GAME_OBJECT_H


