#pragma once

#ifndef RENDER_MAIN_H
#define RENDER_MAIN_H


//Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que queramos exportar 

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif


#include <OgreCommon.h>

namespace Ogre {
    class Root;
    class RenderSystem;
    class RenderWindow;
}


namespace vdk_render {
    VDK_API void helloRender();

    class renderModule
    {

    public:
        VDK_API void initRender();
        VDK_API void renderFrame();
        VDK_API Ogre::RenderWindow* getWindow();
        ~renderModule();

    private:
        Ogre::Root* root;  /**< Root de Ogre */
        Ogre::RenderSystem* rs;
        Ogre::NameValuePairList params;
        Ogre::RenderWindow* window;
    };
}




#endif