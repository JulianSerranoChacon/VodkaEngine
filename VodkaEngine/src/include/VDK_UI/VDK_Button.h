#pragma once

#ifndef VDK_BUTTON_H
#define VDK_BUTTON_H
// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_Panel.h"
#include "VDK_Label.h"
#include "VDK_UIContainer.h"

namespace vdk_UI
{

VDK_API class VDK_Button: public VDK_UIContainer
{
public:
    /**
     * @brief Crea un Boton dentro de la IU, no puede haber duplicidad de nombres
     * @param name Nombre del panel, no se puede repetir
     * @param text Texto que aparecerá delante del botón
     * @return
     */
    VDK_API VDK_Button(std::string name, std::string text = "",
                       std::string font = "SerifCondensedItalic");

    /**
    * @brief Metodo para setear un material al background de un boton.
    * @param name
    */
    VDK_API virtual void setMaterialName(std::string name);

    /**
     * @brief Metodo que devuelve el Label que contiene el texto del boton
     * @return Label del boton
     */
    VDK_API VDK_Label* getText() { 
        return _text;
    }

    /**
     * @brief 
     * @return Panel del BackgrounPanel del boton
     */
    VDK_API VDK_Panel* getPanel() { 
        return _buttonBackground;
    }



private:    
    VDK_Label*_text;
    VDK_Panel *_buttonBackground;
};

} 
#endif // namespace vdk_UI