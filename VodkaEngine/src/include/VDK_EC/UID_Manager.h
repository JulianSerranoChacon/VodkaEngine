#pragma once


#ifndef UID_MANAGER_H
#define UID_MANAGER_H

#include "Defs.h"

namespace vdk_EC {

class Component;
class GameObject;

/**
* @class UID_Manager
* @brief clase interna para la gestion de los UIDs
*/
VDK_API class UID_Manager {

private:
	static inline uid_t getUID() {
		//si quisieramos dar soporte a multihilo, podriamos usar mutex aqui o declarar global_uid como atomic
		return global_uid++;
	}

	static uid_t global_uid;

public:
	//solo GameObject y Component pueden llamar al getUID
	friend GameObject;
	friend Component;
};



}




#endif // !UID_MANAGER_H

