#pragma once

#ifndef RENDER_OBJECT_H
#define RENDER_OBJECT_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include <string>

namespace Ogre
{
class SceneNode;
class Entity;

}

namespace vdk_render
{
VDK_API class RenderObject
{
public:
	//vamos a asumir q se crea en render manager y tenemos acceso a el scene manager
	//string con el nombre del mesh
    VDK_API RenderObject(std::string);
	//string con nombre del mesh, string con la ruta a incluir
    VDK_API RenderObject(std::string, std::string);

	

private:


};

}
 #endif


