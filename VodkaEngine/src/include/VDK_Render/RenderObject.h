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

} // namespace Ogre



namespace vdk_render
{
class RenderManager; 


VDK_API class RenderObject
{
public:
	//@brief constructora de un RenderObject a partir de un nombre. El RenderObject tiene que estar contenido en la carpeta
    //@brief assets
    //@string nombre del archivo
    VDK_API RenderObject(std::string);

    //@brief método para actualizar la posición, rotación y escala del objeto.
    //vacío por ahora
    VDK_API void Update();

    //métodos temporales (hasta que tengamos transform)
    VDK_API void setScale(float x, float y, float z);
    VDK_API void setPos(float x, float y, float z);

    ~RenderObject();

	

private:
    Ogre::Entity* OgreEnt;
    Ogre::SceneNode *node;
    RenderManager *rdrManager;

    //referencia a nuestra entidad tmbbn

};

}
 #endif


