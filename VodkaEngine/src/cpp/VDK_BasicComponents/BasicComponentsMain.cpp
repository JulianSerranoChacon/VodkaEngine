#include "BasicComponentsMain.h"

#include <iostream>
#include "VDK_EC/ComponentFactory.h"
#include "VDK_EC/EC_Main.h"
#include "VDK_GameTest/TestComponent.h"

namespace vdk_basic_components {


	void helloBasicComponents()
	{
		std::cout << "Hello from BasicComponents module !!!" << std::endl;
	}

	void registerEngineComponents()
	{
		vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_EC::MyComponent>();
	}
}