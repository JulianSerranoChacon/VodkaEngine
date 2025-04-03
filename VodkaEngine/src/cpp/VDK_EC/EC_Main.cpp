#include "EC_Main.h"

#include <iostream>


#include <typeinfo>


#include "UID_Manager.h"

#include "ComponentFactory.h"




namespace vdk_EC {

	void helloEC() {


		
		
	}


	VDK_API void registerEngineComponents()
	{
		ComponentFactory::getInstance()->registerComponent<MyComponent>();
	}

	

}
