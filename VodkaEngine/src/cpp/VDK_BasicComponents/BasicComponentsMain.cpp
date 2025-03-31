#include "BasicComponentsMain.h"

#include <iostream>
#include "VDK_EC/ComponentFactory.h"
#include "VDK_EC/EC_Main.h"
#include "RigidBody.h"
#include "Collider.h"

namespace vdk_basic_components {


	void helloBasicComponents()
	{
		std::cout << "Hello from BasicComponents module !!!" << std::endl;
	}

	void registerEngineComponents()
	{
		vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_EC::MyComponent>();
		vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_physics::Collider>();
		vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_physics::RigidBody>();
		
		//vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_EC::MyComponent>();
		//vdk_EC::ComponentFactory::getInstance()->registerComponent<vdk_physics::Collider>();
	}
}