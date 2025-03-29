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
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include <vector>

namespace Ogre
{
OGRE_DEBUG_NS_BEGIN
class Root;
class OverlaySystem;
OGRE_DEBUG_NS_END
class RenderSystem;
class RenderWindow;
class SceneManager;
class SceneNode;
// class NameValuePairList;
} // namespace Ogre

namespace vdk_render
{
class RenderObject;

struct WindowInfo;
class Window;

VDK_API class RenderManager
{

public:
    //@brief para acceder a la instancia del Singleton
    VDK_API static RenderManager *getInstance()
    {
        // If the instance doesn't exist, create it
        if(instance == nullptr)
        {
            instance = new RenderManager();
        }
        return instance;
    }

    //@brief Inicializa el render de Ogre
    VDK_API void initRender();

    //@brief crea una escena, por ahora este metodo es una prueba y altamente refactorizable
    VDK_API void setUpMockScene();

    //@brief renderiza un �nico frame
    VDK_API void renderFrame();

    //@brief actualiza los renderObjects de la escena
    VDK_API void updateRenderObjects(float deltaTime);

    //@brief suscribe el RenderObject del vector de actualizacion
    VDK_API void subscribeRenderObject(RenderObject *);

    //@brief desuscribe el RenderObject del vector de actualizacion
    VDK_API void desubscribeRenderObject(RenderObject *);

    //@brief Devuelve el puntero al sceneManager de Ogre
    //@return puntero al sceneManager;
    VDK_API inline Ogre::SceneManager *getSceneManager() { return _sceneManager; }

    //@brief Destructor de RenderManager
    VDK_API ~RenderManager();

    //@brief Libera los recursos de Ogre
    VDK_API void free();

    // @brief Devuelve el puntero a Window gestionada por el RenderManager
    // @return puntero a Window
    VDK_API Window *getWindow() { return _mainWindow; }

    //TEMP: coge la ventana de sdl y la pone como param
    VDK_API inline void setWindowHandle(void *win) { _windowHandle = win; }

private:
    //@brief Inicializa los grupos de recursos de ogre accediendo al resources.cfg situado en la
    //carpeta dependencies/ogre
    VDK_API void initResourceGroups();
    //guarrada r�pida
    VDK_API RenderManager() { 
    }
    

    Ogre::Root *_root; /**< Root de Ogre */
    Ogre::RenderSystem *_renderSystem;
    Ogre::SceneManager *_sceneManager; /**< SceneManger de Ogre */
    Ogre::SceneNode *_camNode;

    Ogre::OverlaySystem *_overlaySystem; /**< OverlaySystem para la UI */

    std::vector<RenderObject *> _renderObjects; /** Vector de renderObjects subscritos a la escena que se actualizar�n*/

    Window *_mainWindow;

    // podemos incluir un vector de sceneNodes, o iterar sobre los hijos supongo
    static RenderManager *instance;

    void *_windowHandle;
};
} // namespace vdk_render

// RenderManager *RenderManager::instance = nullptr;

#endif