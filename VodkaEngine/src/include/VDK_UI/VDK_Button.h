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
#include <functional> 
#include <list>

namespace vdk_UI
{
using CallbackClickeable = std::function<void(void)>;

VDK_API class VDK_Button: public VDK_UIContainer
{
public:
    /**
     * @brief Crea un Boton dentro de la IU, no puede haber duplicidad de nombres
     * @param name Nombre del panel, no se puede repetir
     * @param text Texto que aparecerá delante del botón
     * @return
     */
    VDK_Button(std::string name, std::string text = "",
                       std::string font = "SerifCondensedItalic");

    virtual ~VDK_Button();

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

    //VDK_API void Prueba(const vdk_input::Action::ActionContext &context);

    /**
     * @brief Registra un callback dentro del boton
     * @param callback Callback a registrar
     * @return retorna un iterador al callback de dentro de la lista del boton
     */
    VDK_API std::list<CallbackClickeable>::iterator registerOnClickEnterCallback(const CallbackClickeable &callback);


    /**
     * @brief Desregistra un callback del boton.
     * @param callbackIt Iterador que apunta a la posición del callback en la lista del boton.
     * @return 
     */
    VDK_API void deRegisterOnClickEnterCallback(std::list<CallbackClickeable>::iterator callbackIt);

    /**
     * @brief Metodo al que se invoca al clicar un boton
     * @return 
     */
    VDK_API void OnClickEnter();

    /**
     * @brief Registra un callback dentro del boton
     * @param callback Callback a registrar
     * @return retorna un iterador al callback de dentro de la lista del boton
     */
    VDK_API std::list<CallbackClickeable>::iterator registerOnClickExitCallback(const CallbackClickeable& callback);

    /**
     * @brief Desregistra un callback del boton.
     * @param callbackIt Iterador que apunta a la posición del callback en la lista del boton.
     * @return
     */
    VDK_API void deRegisterOnClickExitCallback(std::list<CallbackClickeable>::iterator callbackIt);

    /**
    * @brief Metodo al que se invoca al soltar un boton
    * @return
    */
    VDK_API void OnClickExit();

    /**
    * @brief Metodo al que se invoca para centrar el texto
    * @return
    */
    VDK_API void CenterText();

    /**
     * @brief Metodo que comprueba si se está clicando encima del boton
     * @param x X del raton
     * @param y Y del raton
     * @return 
     */
    VDK_API bool isMouseInBox(float x, float y);


private:    
    VDK_Label*_text;    
    //vdk_input::Action::ActionCallList::iterator mouseUI;

    //bool _isPressed;
    std::list<CallbackClickeable> _callbacksClickEnterList;

    std::list<CallbackClickeable> _callbacksClickExitList;
};

} 
#endif // namespace vdk_UI