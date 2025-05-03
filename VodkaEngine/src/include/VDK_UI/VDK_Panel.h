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

#include "VDK_UIContainer.h"
#include <string>

namespace vdk_UI
{

VDK_API class VDK_Panel : public VDK_UIContainer
{
public:
    /**
     * @brief Crea un panel dentro de la IU, no puede haber duplicidad de nombres
     * @param name Nombre del panel, no se puede repetir
     * @return 
     */
    VDK_Panel(std::string name);
    virtual ~VDK_Panel(){ };
};
} // namespace vdk_UI

#endif