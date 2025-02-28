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
    //@brief para acceder a la instancia del Singleton
    static RenderManager &getInstance()
    {
        // If the instance doesn't exist, create it
        if(!instance)
        {
            instance = new RenderManager();
        }
        return *instance;
    }


    //@brief Inicializa el render de Ogre
    VDK_API void initRender();
    
    //@brief crea una escena, por ahora este metodo es una prueba y altamente refactorizable
    VDK_API void setUpMockScene();

    //@brief renderiza un único frame
    VDK_API void renderFrame();

    //@brief Destructor de RenderManager
    VDK_API ~RenderManager();

    //@brief Libera los recursos de Ogre
    VDK_API void free();

    // @brief Devuelve el puntero a la ventana de Ogre
    // @return puntero a la ventana de Ogre
    VDK_API inline Ogre::RenderWindow *getWindow() { 
        return _window; 
    }

    // @brief Devuelve el puntero al nodo de la camara de Ogre
    // @return puntero al nodo de la camara de Ogre
    VDK_API inline Ogre::SceneNode *getCameraNode() {
        return _camNode; 
    }

private:

    //@brief Inicializa los grupos de recursos de ogre accediendo al resources.cfg situado en la carpeta dependencies/ogre
    VDK_API void initResourceGroups();
    //guarrada rápida
    VDK_API RenderManager() { 
        initRender();
    }

    static RenderManager *instance;
    

    Ogre::Root *_root; /**< Root de Ogre */
    Ogre::RenderSystem *_renderSystem;
    Ogre::RenderWindow *_window;
    Ogre::SceneManager *_sceneManager; /**< SceneManger de Ogre */
    Ogre::SceneNode *_camNode;
    // podemos incluir un vector de sceneNodes, o iterar sobre los hijos supongo
    ;
};
} // namespace vdk_render

//RenderManager *RenderManager::instance = nullptr;

#endif