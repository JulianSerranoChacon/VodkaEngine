#pragma once
#include "GameTestMain.h"


#include <iostream>

#include <VDK_EC/ComponentFactory.h>

#include "TestComponent.h"


void registerComponents(){

	
	//std::cout << typeid(TestComponent).name() << std::endl;


	std::cout << "Registrando componentes ..." << std::endl;

	vdk_EC::ComponentFactory::getInstance()->registerComponent<TestComponent>();

	std::cout << "Test Component registrado" << std::endl;

}