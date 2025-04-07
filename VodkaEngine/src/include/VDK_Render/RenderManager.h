#pragma once

#ifndef RENDER_MANAGER_H
#define RENDER_MANAGER_H

// definimos la macro OGRE_DEBUG_NS_BEGIN/END para que al enlazar con VDK_Main no se queje
// importante usar solo punteros para no tener que incluir mas .h aqui (ya que entonces hay que
// incluirlos en el VDK_Main tambien)
#if defined(_MSC_VER) && defined(_DEBUG)
#define OGRE_DEBUG_NS_BEGIN namespace DEBUG_BUILD_REQUIRED {
#define OGRE_DEBUG_NS_END }

#include <map>
#include <string>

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
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include <vector>

namespace Ogre
{
OGRE_DEBUG_NS_BEGIN
class Root;
OGRE_DEBUG_NS_END
class RenderSystem;
class RenderWindow;
class SceneManager;
class SceneNode;
class OverlaySystem;
} // namespace Ogre

//#include <VDK_Utils/checkML.h>


class SGTechniqueResolverListener;

namespace vdk_render
{
class RenderObject;
class CameraComponent;

struct WindowInfo;
class Window;
VDK_API class RenderManager
{
public:
    //@brief para acceder a la instancia del Singleton
    VDK_API static RenderManager *getInstance();

    //@brief crea e inicializa la instancia del Singleton
    VDK_API static void init();

    // destruye la instancia del Singleton
    VDK_API static void close();

    //@brief crea una escena, por ahora este metodo es una prueba y altamente refactorizable
    VDK_API void setUpMockScene();

    //@brief renderiza un �nico frame
    VDK_API void renderFrame();

    //@brief actualiza los renderObjects de la escena
    //VDK_API void updateRenderObjects(float deltaTime);

    ////@brief suscribe el RenderObject del vector de actualizacion
    //VDK_API void subscribeRenderObject(RenderObject *);

    ////@brief desuscribe el RenderObject del vector de actualizacion
    //VDK_API void desubscribeRenderObject(RenderObject *);

    //@brief Devuelve el puntero al sceneManager de Ogre
    //@return puntero al sceneManager;
    VDK_API inline Ogre::SceneManager *getSceneManager() { return _sceneManager; }

    // @brief Devuelve el puntero a Window gestionada por el RenderManager
    // @return puntero a Window
    VDK_API inline Window *getWindow() { return _mainWindow; }

    // @brief Devuelve el puntero a la RenderWindow, ventana de la escena de Ogre
    // @breif puntero a Ogre::RenderWindow
    VDK_API inline Ogre::RenderWindow *getOgreWindow() { return _mainOgreWindow; }

private:
    //@brief Inicializa los grupos de recursos de ogre accediendo al resources.cfg situado en la
    // carpeta dependencies/ogre
    VDK_API void initResourceGroups();
    RenderManager();
    ~RenderManager();

    //@brief Inicializa el render de Ogre
    VDK_API void initRender();

    VDK_API void createMainCamera();

    Ogre::Root *_root; /**< Root de Ogre */
    Ogre::RenderSystem *_renderSystem;
    Ogre::SceneManager *_sceneManager; /**< SceneManger de Ogre */
    Ogre::SceneNode *_camNode;
    SGTechniqueResolverListener *_listener;

    Ogre::OverlaySystem *_overlaySystem; /**< OverlaySystem para la UI */

    Window *_mainWindow;                 /**< Ventana SDL */
    Ogre::RenderWindow *_mainOgreWindow; /**< Ventana Ogre */
        

    VDK_API static RenderManager *instance;
};
} // namespace vdk_render

#endif