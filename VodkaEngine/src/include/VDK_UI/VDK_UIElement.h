#pragma once

#ifndef VDK_UIELEMENT_H
#define VDK_UIELEMENT_H

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include <OgreOverlayElement.h>

namespace vdk_UI
{

VDK_API class VDK_UIElement
{
public:
    void setPosition(float left, float top);
    void setDimensions(float widht, float height);
    void show();

protected:
    Ogre::OverlayElement *el;
};
} // namespace vdk_UI

#endif