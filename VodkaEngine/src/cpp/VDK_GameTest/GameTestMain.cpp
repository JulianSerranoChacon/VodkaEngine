#pragma once
#include "GameTestMain.h"

void registerComponents(){


	std::cout << "Registrando componentes ..." << std::endl;

	vdk_EC::ComponentFactory::Instance().registerComponent<TestComponent>();

	std::cout << "Test Component registrado" << std::endl;

}