#pragma once


#include "ComponentFactory.h"


namespace vdk_EC {

	//inicializacion en nullptr
	ComponentFactory* ComponentFactory::_instance = nullptr;


	ComponentFactory* ComponentFactory::getInstance()
	{
		return _instance;
	}

	void ComponentFactory::init()
	{
		if (_instance == nullptr) {
			_instance = new ComponentFactory();
		}
	}

	void ComponentFactory::close()
	{
		if (_instance != nullptr) {
			delete _instance;
			_instance = nullptr;
		}
	}

}