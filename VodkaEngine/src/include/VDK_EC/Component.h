#pragma once

#ifndef COMPONENT_H
#define COMPONENT_H

//incluir macros de exportacion/importacion
#include "Defs.h"

#include "UID_Manager.h"
#include "Serializable.h"

namespace vdk_EC {


//forward declaration
class GameObject;
class Scene;
class Component_UI;

//clase principal de la que heredaran todos los componentes
VDK_API class Component : public Serializable{

public:

	//se llama 1 sola vez al crear el componente, en el instante en el que se crea (despues de todas las asignaciones de referencias)
	virtual void awake() {};

	//se llama 1 sola vez al meter al componente en el bucle de juego (despues de todos los awake)
	virtual void start() {};

	//se llama todos los frames
	virtual void update() {};

	//se llama todos los frames, garantizando que se hayan ejecutado todos los update
	virtual void lateUpdate() {};
	
	//se llama cada un intervalo fijo de tiempo FIXED_DELTA_TIME, al inicio del frame, despues de start y antes que update
	virtual void fixedUpdate() {};


	//se llama cuando el componente pasa a la lista de componentes que se ejecutan (las veces que ocurra)
	//si el componente se crea activo, se llama despues de el start
	virtual void onEnable() {};

	//se llama cuando el componente pasa a la lista de componentes que no se ejecutan (las veces que ocurra)
	//si el componente no se crea activo, NO se llama al inicio
	//se llama antes de onDestroy , cuando se destruye el objeto
	virtual void onDisable() {};

	//se llama cuando se destruye el componente, puede ocurrir al usar remove component o cuando se destruye el objeto o escena a la que pertenecen
	//se llama despues de onDisable en la llamada a Destroy
	virtual void onDestroy() {};

	
	virtual GameObject* getGameObject() final { return _gameObject; }


	//ENABLED 
	//se declara en el scene ya que se puede llamar a OnEnable/OnDisable
	inline void setEnabled(bool b);
	virtual inline bool isEnabled() const final { return _enabled; }



protected:

	//constructor protected, para no poder hacer new component,
	//pero para que las hijas puedan llamar correctamente al constructor y destructor

	//ambos vacios, no crean ni destruyen nada
	Component() {};
	virtual ~Component() {};

	//constructor por copia
	Component(const Component& other) 
		: _uid(UID_Manager::getUID()),//generamos un nuevo UID
		_gameObject(nullptr),//se debera asignar desde fuera
		_enabled(other._enabled)
	{}



	

	//para que los componentes puedan acceder a su uid
	//final para evitar que se pueda sobreescribir, 
	virtual uid_t getUID() const final {
		return _uid;
	}


private:

	//puntero a la entidad a la que pertenece el componente
	GameObject* _gameObject = nullptr;

	//por defecto a habilitado
	bool _enabled = true;

	//para indicar si el componente va a ser destruido (si _alive es false, no se permite llamar a onEnable/onDisable)
	bool _alive = true;

	CompType _myType;


	//identificador unico, para busquedas rapidas en la escena
	//privado para gestionar su asignacion
	uid_t _uid = UID_Manager::getUID();

public:

	//para que scene pueda acceder a atributos de la clase
	friend Scene;

	friend Component_UI;
};




}


#endif // !COMPONENT_H
