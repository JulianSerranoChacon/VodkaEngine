#pragma once


#include "ComponentFactory.h"


namespace vdk_EC {

	ComponentFactory* ComponentFactory::_instance = nullptr;

	ComponentFactory& ComponentFactory::Instance()
	{
		return *_instance;
	}

}