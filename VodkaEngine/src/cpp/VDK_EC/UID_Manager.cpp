#pragma once

#include "UID_Manager.h"

namespace vdk_EC {

//inicializamos el uid a 0
uid_t UID_Manager::global_uid = 0;

//inicializamos el ultimo componente a nullprt
Component* UID_Manager::_lastComponentCreated = nullptr;


VDK_API uid_t UID_Manager::getUID()
{
	//si quisieramos dar soporte a multihilo, podriamos usar mutex aqui o declarar global_uid como atomic
	return global_uid++;
}
VDK_API Component* UID_Manager::getLastComponentCreated()
{
	return _lastComponentCreated;
}
VDK_API void UID_Manager::setLastComponentCreated(Component* c)
{
	_lastComponentCreated = c;
}
}