#pragma once

#ifndef BASIC_COMPONENTS_MAIN_H
#define BASIC_COMPONENTS_MAIN_H

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

//#include "VDK_Utils/checkML.h"

namespace vdk_basic_components {

    /**
    * @brief esta funcion se encarga de registrar todos los componentes basicos del motor
    */
    VDK_API void registerEngineComponents();

    /**
    * @brief esta funcion se encarga de quitar el registro de todos los componentes basicos del motor
    */
    VDK_API void unregisterEngineComponents();
}





#endif