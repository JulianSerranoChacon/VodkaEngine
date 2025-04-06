#pragma once


#ifndef UID_MANAGER_H
#define UID_MANAGER_H

#include "Defs.h"
//#include "../VDK_Utils/checkML.h"

namespace vdk_EC {

class Component;
class GameObject;
class VDK_Object;
class Scene;

/**
* @class UID_Manager
* @brief clase interna para la gestion de los UIDs
* 
* Tambien guarda un puntero al ultimo componente creado, para la gestion de referencias
*/
VDK_API class UID_Manager {

private:

	//NOTA: no puede ir con inline porque daria error de linkado al usar VDK_API
	//al usar inline (o al definir una funcion en el .h), las funciones no generan simbolo de exportado en las dll
	VDK_API static uid_t getUID();


	VDK_API static Component* getLastComponentCreated();
	VDK_API static void setLastComponentCreated(Component* c);

	static uid_t global_uid;

	//puntero al ultimo componente creados
	static Component* _lastComponentCreated;

public:

	//CLASES FRIEND

	//solo VDK_Object, GameObject , Component y Scene pueden llamar al getUID
	friend VDK_Object;
	friend GameObject;
	friend Component;

	friend Scene;
};



}




#endif // !UID_MANAGER_H

