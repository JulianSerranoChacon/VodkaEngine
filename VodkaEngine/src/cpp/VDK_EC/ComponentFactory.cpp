#pragma once


#include "ComponentFactory.h"


namespace vdk_EC {

	ComponentFactory* ComponentFactory::_instance = nullptr;

	ComponentFactory::ComponentFactory()
	{
		if (_instance == nullptr) {
			_instance = this;
		}
		else {
			delete this;
		}
	}

	ComponentFactory::~ComponentFactory()
	{
		if (_instance == this) {
			_instance = nullptr;
		}
	}

	ComponentFactory& ComponentFactory::Instance()
	{
		return *_instance;
	}

}