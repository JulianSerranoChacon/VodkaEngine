#pragma once

#ifndef RENDER_MANAGER_H
#define RENDER_MANAGER_H

// definimos la macro OGRE_DEBUG_NS_BEGIN/END para que al enlazar con VDK_Main no se queje
// importante usar solo punteros para no tener que incluir mas .h aqui (ya que entonces hay que
// incluirlos en el VDK_Main tambien)
#if defined(_MSC_VER) && defined(_DEBUG)
#define OGRE_DEBUG_NS_BEGIN namespace DEBUG_BUILD_REQUIRED {
#define OGRE_DEBUG_NS_END }

namespace Ogre
{
namespace DEBUG_BUILD_REQUIRED
{
}

using namespace DEBUG_BUILD_REQUIRED;
} // namespace Ogre
#else
#define OGRE_DEBUG_NS_BEGIN
#define OGRE_DEBUG_NS_END
#endif


// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif


namespace Ogre
{
OGRE_DEBUG_NS_BEGIN
class Root;
OGRE_DEBUG_NS_END
class RenderSystem;
class RenderWindow;
class SceneManager;
class SceneNode;
} // namespace Ogre

namespace vdk_render
{
VDK_API class RenderManager
{

public:
    VDK_API void InitRender();
    VDK_API void setUpMockScene();
    VDK_API void renderFrame();
    VDK_API ~RenderManager();
    VDK_API void free(); //para borrar sin eliminar RenderManager

    // @brief Devuelve el puntero a la ventana de Ogre
    // @return puntero a la ventana de Ogre
    VDK_API Ogre::RenderWindow *getWindow() { 
        return window; 
    }

    // @brief Devuelve el puntero al nodo de la camara de Ogre
    // @return puntero al nodo de la camara de Ogre
    VDK_API Ogre::SceneNode *getCameraNode() {
        return camNode; 
    }

private:
    VDK_API void initResourceGroups();

    Ogre::Root *root; /**< Root de Ogre */
    Ogre::RenderSystem *rs;
    Ogre::RenderWindow *window;
    Ogre::SceneManager *sManager; /**< SceneManger de Ogre */
    Ogre::SceneNode *camNode;
    // podemos incluir un vector de sceneNodes, o iterar sobre los hijos supongo
    ;
};
} // namespace vdk_render


#endif