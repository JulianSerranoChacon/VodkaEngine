#include "EC_Main.h"

#include <iostream>


#include <typeinfo>


#include "UID_Manager.h"

#include "ComponentFactory.h"



namespace vdk_EC {



	void helloEC() {


		//std::cout << UID_Manager::getUID() << std::endl;

		std::cout << typeid(MyComponent).name();

		MyComponent m;

		Scene s;

		//GameObject* g = s.addGameObject();
		
		/*g->addComponent<MyComponent>();
		g->removeComponent<MyComponent>();

		std::cout << (g->getComponent<MyComponent>() == nullptr)  << std::endl;*/



		std::cout << "Hello from EC module !!!" << '\n';
	}

	VDK_API void registerEngineComponents()
	{
		ComponentFactory* cf = new ComponentFactory();

		ComponentFactory::Instance().registerComponent<MyComponent>();
	}

}
