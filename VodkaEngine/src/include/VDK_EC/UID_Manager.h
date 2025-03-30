#pragma once


#ifndef UID_MANAGER_H
#define UID_MANAGER_H

#include "Defs.h"

namespace vdk_EC {

class Component;
class GameObject;
class VDK_Object;

/**
* @class UID_Manager
* @brief clase interna para la gestion de los UIDs
*/
VDK_API class UID_Manager {

private:

	//NOTA: no puede ir con inline porque daria error de linkado al usar VDK_API
	//al usar inline (o al definir una funcion en el .h), las funciones no generan simbolo de exportado en las dll
	VDK_API static uid_t getUID();

	VDK_API static uid_t global_uid;

public:
	//solo VDK_Object, GameObject y Component pueden llamar al getUID
	friend VDK_Object;
	friend GameObject;
	friend Component;
};



}




#endif // !UID_MANAGER_H

