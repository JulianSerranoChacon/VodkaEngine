#pragma once

#ifndef DEFS_H
#define DEFS_H


//Este fichero contiene definiciones comunes a todo el modulo, como por ejemplo las macros de exportacion/importacion



//para usar uint_32_t
#include <cstdint>



//Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que queramos exportar 

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

namespace vdk_EC {

//tipo para los identificadores unicos, 2^16 se puede quedar corto (64.000 cmp/entidades), 2^64 es absurdamente grande 
using uid_t = uint32_t;

//tipo para las layer de ui, con 256 layers de ui basta, asi reducimos el uso de memoria en los componentes de ui
using ui_layer_t = uint8_t;

//tipos de componentes, para agruparlos segun intereses
VDK_API enum  class CompType : uint8_t
{
	PHYSICS, RENDER, UI, UPDATE, //IMPORTANTE: usamos UPDATE como indice de cuantos genericos hay, cuidado si se agregan mas tipos
	TYPES_COUNT //No quitar, para llevar la cuenta de cuantos tipos hay
};



}



#endif // !DEFS_H


