#pragma once

#ifndef LIGHT_WRAPPER_H
#define LIGHT_WRAPPER_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

namespace Ogre
{
	class Light;
	class SceneNode;






}





#endif
