#pragma once

#ifndef VDK_PANEL_H
#define VDK_PANEL_H
// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_UIElement.h"
#include <string>

namespace vdk_UI
{

VDK_API class VDK_Panel : public VDK_UIElement
{
public:
    VDK_Panel(std::string name);

    Ogre::OverlayContainer *getaPan() { return panel; }

    private:
    Ogre::OverlayContainer *panel;
};
} // namespace vdk_UI

#endif