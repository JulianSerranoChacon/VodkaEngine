#pragma once


#ifndef UID_MANAGER_H
#define UID_MANAGER_H

#include "Defs.h"

namespace vdk_EC {

//esta clase NO se exporta ya que no queremos que se use desde fuera	
class UID_Manager {

public:
	static inline uid_t getUID() {
		return global_uid++;
	}

private:
	static uid_t global_uid;

};



}




#endif // !UID_MANAGER_H

