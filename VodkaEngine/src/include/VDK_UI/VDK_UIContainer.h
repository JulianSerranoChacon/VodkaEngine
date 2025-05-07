#pragma once

#ifndef VDK_UICONTAINER_H
#define VDK_UICONTAINER_H
// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_UIElement.h"

namespace Ogre {
    class OverlayContainer;
    class Overlay;
}

namespace vdk_UI
{

VDK_API class VDK_UIContainer : public VDK_UIElement
{
public:
    virtual ~VDK_UIContainer();
    /**
     * @brief Metodo que registra el contenedor en un overlay.
     * @param overlay Overlay en el que se registrara el contenedor.
     */
    VDK_API virtual void registerInOverlay(Ogre::Overlay *overlay);

    /**
     * @brief incluye un hijo al contenedor
     * @param child Hijo que se quiere añadir
     * @return 
     */
    VDK_API virtual void addChild(VDK_UIElement* child);

protected:
    Ogre::OverlayContainer *cont = nullptr;
};
} // namespace vdk_UI

#endif