#pragma once


#ifndef RENDER_MAIN_H
#define RENDER_MAIN_H



//definimos la macro OGRE_DEBUG_NS_BEGIN/END para que al enlazar con VDK_Main no se queje
//importante usar solo punteros para no tener que incluir mas .h aqui (ya que entonces hay que incluirlos en el VDK_Main tambien)

//Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que queramos exportar 

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif


namespace vdk_render {
    VDK_API void helloRender();

}




#endif