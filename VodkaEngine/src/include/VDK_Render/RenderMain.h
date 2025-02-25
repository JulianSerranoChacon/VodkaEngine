#pragma once


#ifndef RENDER_MAIN_H
#define RENDER_MAIN_H



//definimos la macro OGRE_DEBUG_NS_BEGIN/END para que al enlazar con VDK_Main no se queje
//importante usar solo punteros para no tener que incluir mas .h aqui (ya que entonces hay que incluirlos en el VDK_Main tambien)
#if defined(_MSC_VER) && defined(_DEBUG)
#define OGRE_DEBUG_NS_BEGIN namespace DEBUG_BUILD_REQUIRED {
#define OGRE_DEBUG_NS_END }
namespace Ogre { namespace DEBUG_BUILD_REQUIRED {} using namespace DEBUG_BUILD_REQUIRED; }
#else
#define OGRE_DEBUG_NS_BEGIN
#define OGRE_DEBUG_NS_END
#endif

#include <vector>   //SUPER TEMPORAL LO PROMETO

//Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que queramos exportar 

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif


namespace Ogre {
    OGRE_DEBUG_NS_BEGIN
    class Root;
    OGRE_DEBUG_NS_END
    class RenderSystem;
    class RenderWindow;
    class SceneManager;
    class SceneNode;
}

namespace vdk_render {
    VDK_API void helloRender();

    VDK_API class RenderModule
    {

    public:
        VDK_API void InitRender();
        VDK_API void setUpMockScene();
        VDK_API void renderFrame();
        VDK_API Ogre::RenderWindow* getWindow();
        ~RenderModule();

    private:
        VDK_API void initResourceGroups();
        VDK_API void initPlugins();

        Ogre::Root* root;  /**< Root de Ogre */
        Ogre::RenderSystem* rs;
        Ogre::RenderWindow* window;
        Ogre::SceneManager* sManager; /**< SceneManger de Ogre */
        Ogre::SceneNode* camNode;
        //podemos incluir un vector de sceneNodes, o iterar sobre los hijos supongo
    };
}




#endif