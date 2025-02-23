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


#include "GameObject.h"



namespace vdk_EC {


class Component;


VDK_API class Scene {


public:


	//para las listas de componentes usamos un hashmap id -> componente
	//asi podemos buscar los componentes en O(1) para eliminarlos y cambiarlos de lista
	//los recorridos siguen siendo O(n)
	//nos ahorramos tener que buscar que entidades tienen que componentes en cada frame
	using componentList = std::unordered_map<uid_t, Component*>;


	enum class CompType : uint8_t
	{
		PHYSICS, RENDER, UI, UPDATE //IMPORTANTE: usamos UPDATE como indice de cuantos genericos hay, cuidado si se agregan mas tipos
	};

	//nombres especificos de los componentes 
	std::vector<std::set<std::string>> compNames = {
		{"class vdk_physics::Rigidbody"},//PHYSICS
		{"class vdk_render::Mesh3D","class vdk_render::Animator"},//RENDER
		{"class vdk_UI::Button"},//UI
		//else : UPDATE
	};

	template<typename T>
	CompType getCompType() {
		auto name = typeid(T).name();

		return getCompType(name);
	}

	CompType getCompType(std::string name) {

		for (int i = 0; i < compNames.size(); i++) {
			for (auto s : compNames[i]) {
				if (s == name) return (CompType)i;
			}
		}
		//si no coincide con ninguno es update
		return CompType::UPDATE;
	}


	struct CompDataGeneric {

		//lista de componentes actuales
		componentList list;
		
		//componentes que se deben eliminar este frame
		std::vector<uid_t> toBeDeleted;

		//componentes que se deben añadir este frame
		std::vector<Component*> newComponents;
	};

	struct CompDataUI
	{
		std::map<ui_layer_t, componentList> _uiComponents;


		//componentes que se deben eliminar este frame
		std::vector<uid_t> toBeDeleted;

		//componentes que se deben añadir este frame
		std::vector<Component*> newComponents;
	};

	//lista para componentes PHYSICS,RENDER,UPDATE
	std::vector<CompDataGeneric> compDataGenericList;

	//data para los elementos de la UI
	CompDataUI compDataUI;



	//layer / componentList
	// int es la layer, para cada layer, hay una lista de componentes
	//conocer rapidamente cuales son los ui components
	//renderizarlos en orden de layer
	std::map<ui_layer_t,componentList> _uiComponents;

	//conocer que elementos tienen rigidbody
	//los elementos que tienen rigidbody, deben actualizar su posicion en la escena de fisicas antes de llamar a la simulacion
	componentList physicsComponents;

	//conocer que elementos tienen render
	//los elementos de render tendran que llamar al render una sola vez y en un momento determinado
	componentList renderComponents;


	//el resto de componentes, llama a su update,lateupdate, fixed update... constantemente
	componentList updateComponents;


	//problemas:
	//- duplicacion de listas (scenes y GameObjects)
	//- eliminacion de los componentes de ambas listas -> lo solucionamos con uids



	

	//templates de componentes

	template<typename T, typename ...Ts>
	inline T* addComponent(GameObject gameObject, Ts &&... args) {
		
		auto& list = gameObject->_components;
		auto comp = list.find(typeid(T).name())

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

		//agregar el componente a la lista de componentes de la entidad 
		//despues de addComponent se espera que getComponent devuelva el componente

		//agregar el componente a lista de new components


		//ejecutar el awake del componente

		//devolvemos el componente que acabaos de crear
		return nullptr;
	}

	template<typename T>
	inline void removeComponent(GameObject gameObject) {
		
		auto& list = gameObject->_components;
		auto comp = list.find(typeid(T).name())

		//si el componente esta en la lista
		if (comp != list.end()) {

			//agregar a lista de toBeDeleted de componentes

			//se quita de la lista de componentes de la entidad
			//despues de hacer removeComponent se espera que getComponent devuelva nullptr


			//en el refresh de la lista se deberia:

			//llamar al onDestroy del componente


			//eliminar el componente (del gameObject y de su lista de la escena)

		}
		//si el componente no esta en la lista

	}

	template<typename T>
	inline T* getComponent(GameObject* gameObject) {

		auto& list = gameObject->_components;
		auto comp = list.find(typeid(T).name())
		return comp != list.end() ? comp : nullptr;
	}

	template<typename T>
	inline bool hasComponent(GameObject* gameObject) const {

		auto& list = gameObject->_components;
		auto comp = list.find(typeid(T).name())
		return comp != list.end();
	}





};




template<typename T, typename ...Ts>
inline T* GameObject::addComponent(Ts &&... args) {
	return _scene->addComponent(args);
}
template<typename T>
inline void GameObject::removeComponent() {
	_scene->removeComponent();
}
template<typename T>
inline T* GameObject::getComponent() {
	return _scene->getComponent();
}

template<typename T>
inline bool GameObject::hasComponent() const{
	return _scene->hasComponent();
}








}










#endif // !SCENE_H





