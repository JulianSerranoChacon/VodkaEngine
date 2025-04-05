#pragma once

#ifndef VDK_UILABEL_H
#define VDK_UILABEL_H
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

VDK_API class vdk_Label : public VDK_UIElement
{
public:
    /**
     * @brief Elemento de UI que muestra un texto, no puede haber duplicidad de nombres
     * @param name Nombre del elemento
     * @param mssg Mensaje que muestra el elemento
     * @return 
     */
    VDK_API vdk_Label(std::string name, std::string mssg = "",
                      std::string font = "SerifCondensedItalic");

    VDK_API void setMssg(std::string mssg);

    VDK_API void setFont(std::string font);

private:
    std::string _mssg;
};
} // namespace vdk_UI

#endif