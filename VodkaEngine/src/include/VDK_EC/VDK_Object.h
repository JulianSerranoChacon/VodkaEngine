#pragma once

#ifndef VDK_OBJECT_H
#define VDK_OBJECT_H

#include "Defs.h"
#include "UID_Manager.h"

namespace vdk_EC {

class Scene;

class VDK_Object {

public:

	VDK_Object() {};

	//constructor por copia
	VDK_Object(const VDK_Object& other) 
		: _uid(UID_Manager::getUID())
	{
			
	}


protected:

	//para que los componentes puedan acceder a su uid
	//final para evitar que se pueda sobreescribir, 
	virtual uid_t getUID() const final {
		return _uid;
	}

private:

	//identificador unico, para busquedas rapidas en la escena
	//privado para gestionar su asignacion
	uid_t _uid = UID_Manager::getUID();

public:
	friend Scene;

};



}




#endif // !VDK_OBJECT_H

