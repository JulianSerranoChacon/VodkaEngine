#pragma once

#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

//necesarios para la lista de componentes
#include <unordered_map>
#include <string>


//incluir macros de exportacion/importacion
#include "Defs.h"

#include "UID_Manager.h"

namespace vdk_EC {


//forward declaration
class Scene;
class Component;
class Component_UI;


//importante: final, ya que no queremos que se herede de esta clase
VDK_API class GameObject final {

public:

	//TEMPLATES PARA COMPONENTES
	//Se declaran en el scene.h ya que ahi se gestiona las listas de componentes
	//se declaran inline ya que son bastante sencillos

	template<typename T, typename ...Ts>
	inline T* addComponent(Ts &&... args);

	template<typename T>
	inline void removeComponent();

	template<typename T>
	inline T* getComponent();

	template<typename T>
	inline bool hasComponent() const;

	//versiones con string en lugar de templates
	//declarados en el scene.h para poder usar inline
	inline Component* addComponent(std::string const& typeName);

	inline void removeComponent(std::string const& typeName);

	inline Component* getComponent(std::string const& typeName);

	inline bool hasComponent(std::string const& typeName) const;

	

	/// LIFE
	//se implementa en el cpp (agregarse a la lista del scene)
	inline void Destroy();
	inline bool isAlive() const { return _alive; }

	/// ACTIVE
	//se declara en el scene ya que puede afectar el OnEnable de los componentes
	inline void setActive(bool b);
	inline bool isActive() const { return _active; }

	inline bool isActiveInHierarchy() const { return _activeInHierarchy; }

private:

	//constructor y destructor privados para que solo el scene los pueda crear y destruir

	//vacio, no inicializa nada
	GameObject() {};

	//llama a un destroy de scene, que hace una destruccion optimizada 
	virtual ~GameObject();

	//constructor por copia
	GameObject(const GameObject& other)
		: _uid(UID_Manager::getUID()),//generamos un nuevo UID
		_scene(nullptr),//se debera asignar desde fuera
		_active(other._active),
		_alive(other._alive)
	{}


	//lista de componentes del GameObject
	//usamos hash map, porque no importa el orden, tenemos accesos O(1) y recorridos O(n)
	//string es el nombre del componente 
	std::unordered_map<std::string, Component*> _components;

	//escena a la que pertenece el objeto
	Scene* _scene = nullptr;

	//identificador unico, para busquedas rapidas en la escena
	const uid_t _uid = UID_Manager::getUID();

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

	//para que pueda acceder a _scene
	friend Component_UI;
};




}






#endif // !GAME_OBJECT_H


