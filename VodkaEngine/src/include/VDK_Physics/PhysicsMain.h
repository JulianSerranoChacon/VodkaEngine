#pragma once

#ifndef PHYSICS_MAIN_H
#define PHYSICS_MAIN_H


//Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que queramos exportar 

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif


namespace vdk_physics {


	VDK_API void helloPhysics();

}




#endif

#pragma once
