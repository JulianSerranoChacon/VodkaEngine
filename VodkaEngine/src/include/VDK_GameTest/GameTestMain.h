#pragma once

#ifndef GAME_TEST_MAIN_H
#define GAME_TEST_MAIN_H


//Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que queramos exportar 

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include <iostream>

#include <VDK_EC/ComponentFactory.h>


#include "TestComponent.h"



//para evitar cambios de nombre
extern "C" {

//funcion global para registrar componentes
VDK_API void registerComponents() {


	std::cout << "Registrando componentes ..." << std::endl;

	vdk_EC::ComponentFactory::Instance().registerComponent<TestComponent>();

	std::cout << "Test Component registrado" << std::endl;

}


}







#endif // !GAME_TEST_MAIN_H
