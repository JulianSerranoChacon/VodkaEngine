#pragma once

#ifndef RENDER_MAIN_H
#define RENDER_MAIN_H


//Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que queramos exportar 

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif


//#include <OgreCommon.h>

//este archivo no es detectado por el vdk_main
//no es necesario incluirlo si tuvieramos ogre bien metido
//entonces la cosa está en añadirlo a cosas del proyecto etcetc
#include <OgrePrerequisites.h>

namespace Ogre {

    OGRE_DEBUG_NS_BEGIN
    class Root;
    class RenderSystem;
    class RenderWindow;
    class NameValuePairList;
    OGRE_DEBUG_NS_END
    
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
        Ogre::NameValuePairList* params;
        Ogre::RenderWindow* window;
    };
}




#endif