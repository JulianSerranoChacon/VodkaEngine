#pragma once

#include "UID_Manager.h"

namespace vdk_EC {

//inicializamos el uid a 0
uid_t UID_Manager::global_uid = 0;


VDK_API uid_t UID_Manager::getUID()
{
	//si quisieramos dar soporte a multihilo, podriamos usar mutex aqui o declarar global_uid como atomic
	return global_uid++;
}
}