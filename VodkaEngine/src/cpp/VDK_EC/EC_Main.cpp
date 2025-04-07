#include "EC_Main.h"

#include <iostream>


#include <typeinfo>


#include "UID_Manager.h"

#include "ComponentFactory.h"
//#include "../VDK_Utils/checkML.h"



namespace vdk_EC {

	void helloEC() {


		
		
	}


	VDK_API void registerEngineComponents()
	{
		ComponentFactory::getInstance()->registerComponent<MyComponent>();
	}

	

}
