#pragma once


#ifndef UID_MANAGER_H
#define UID_MANAGER_H

#include "Defs.h"

namespace vdk_EC {

class Scene;

VDK_API class UID_Manager {

private:
	static inline uid_t getUID() {
		return global_uid++;
	}

	static uid_t global_uid;

public:
	//solo scene puede llamar al getUID
	friend Scene;
};



}




#endif // !UID_MANAGER_H

