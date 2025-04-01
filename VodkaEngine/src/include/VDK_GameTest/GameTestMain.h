#pragma once

#ifndef GAME_TEST_MAIN_H
#define GAME_TEST_MAIN_H



//Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que queramos exportar 

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/ComponentFactory.h"

#include "PlayerMovement.h"

extern "C" {


//funcion global para registrar componentes, NO hay que registrar los componentes del motor,
//el motor ya se encarga de eso
VDK_API void registerComponents();

	auto componentFactory = vdk_EC::ComponentFactory::getInstance();



}






#endif // !GAME_TEST_MAIN_H
