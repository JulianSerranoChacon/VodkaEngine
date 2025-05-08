#pragma once

#ifndef VDK_LABEL_H
#define VDK_LABEL_H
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

VDK_API class VDK_Label : public VDK_UIElement
{
public:
    /**
     * @brief Elemento de UI que muestra un texto, no puede haber duplicidad de nombres
     * @param name Nombre del elemento
     * @param mssg Mensaje que muestra el elemento
     * @param font Fuente que utiliza el texto (Por defecto es SerifCondensedItalic)
     * @return 
     */
    VDK_Label(std::string name, std::string mssg = "",std::string font = "SerifCondensedItalic");

    virtual ~VDK_Label() {};

    /**
     * @brief Metodo que setea el mensaje del label
     * @param mssg Mensaje que mostrará el label
     * @return 
     */
    VDK_API void setMssg(std::string mssg);

    /**
     * @brief Metodo que setea la fuente del label
     * @param Font Fuente con la que se verá el texto del label (Por defecto es SerifCondensedItalic)
     * @return 
     */
    VDK_API void setFont(std::string font);

private:
    std::string _mssg;
};
} // namespace vdk_UI

#endif