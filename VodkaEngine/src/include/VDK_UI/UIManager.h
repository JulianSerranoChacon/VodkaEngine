#pragma once

#ifndef UIMANAGER_H
#define UIMANAGER_H

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif
namespace Ogre
{
class Overlay;
class OverlaySystem;
}

#include "../VDK_Window/Window.h"
#include <string>
#include <vector>


namespace vdk_UI
{
class VDK_Button;
class VDK_Panel;
class VDK_Label;
class VDK_Button;
class VDK_Slider;

VDK_API class UIManager
{
public:
    // METODOS BASICOS DE CLASE

    /**
     * @brief Metodo que inicializa el sistema de UI del motor
     * @param win Puntero a Window que observar
     */
    VDK_API static void init(vdk_render::Window* win);

    /**
     * @brief Metodo que libera el sistema UI del motor
     * @return
     */
    VDK_API static void close(); 

     /**
     * @brief crea la instancia y los recursos que necesite el singleton
     */
    VDK_API static UIManager *getInstance();

    /**
     * @brief Metodo que genera un VDK_Panel y lo devuelve, no se puede repetir el nombre
     * @param name Nombre del panel, no se puede repetir el nombre
     * @return Un VDK_Panel con nombre
     */
    VDK_API VDK_Panel *createPanel(std::string name);

    /**
     * @brief Metodo que genera un VDK_Label y lo devuelve, no se puede repetir el nombre
     * @param name nombre del label
     * @param mssg mensaje del label
     * @param font fuente del label
     * @return un VDK_Label con nombre, mensaje y fuente
     */
    VDK_API VDK_Label *createLabel(std::string name, std::string mssg = "", 
        std::string font = "SerifCondensedItalic");

    /**@brief metdodo que genera un VDK_Button y lo devuelve, no se puede repetir el nombre
    * @param name Nombre del boton
    * @param text Texto que mostrara el boton
    * @param font Fuente que mostrara el boton
    * @return Boton, con VDK_Panel y VDK_Label
    */
    VDK_API VDK_Button *createButton(std::string name, std::string text = "",
                                     std::string font = "SerifCondensedItalic");    

    /**
     * @brief  metdodo que genera un VDK_Slider y lo devuelve, no se puede repetir el nombre
     * @param name Nombre del slider
     * @param value Valor del slider
     * @param minValue Valor minimo para el slider
     * @param maxValue Valor maximo para el slider
     * @return Retornal un VDK_Slider
     */
    VDK_API VDK_Slider *createSlider(std::string name, float value, float minValue = 0,
                                     float maxValue = 1);

    VDK_API float getWindowWidth() {
        return _currentWindow->getWindowInfo().width;
    }

    VDK_API float getWindowHeight() {
        return _currentWindow->getWindowInfo().height;
    }

    VDK_API void addPanelToFunnySliders(VDK_Panel* p) {
        _funnySliderPanels.push_back(p);
    }

    VDK_API void deleteFunnySliders() {
        _overlay->clear();
        for (VDK_Panel* p : _funnySliderPanels) {
            if (p != nullptr) {
                delete p;
                p = nullptr;
            }
        }
        _funnySliderPanels.clear();
    }

private:
    UIManager() = default;
    ~UIManager() = default;

    /**
     * @brief Instancia del singleton de UIManager
     */
    static UIManager *_instance;

    /**
    * @brief Instancia al Overlay
    */
    static Ogre::Overlay *_overlay;

    /**
     * @brief Ventana actual que se usara para ayudar a los elementos del Overlay
     */
    vdk_render::Window* _currentWindow;

    /**
     * @brief Vector con todos los VDK_Panel que se han creado para borrarse posteriormente
     */
    std::vector<VDK_Panel*> _mPanels;

    /**
     * @brief Vector con todos los VDK_Label que se han creado para borrarse posteriormente
     */
    std::vector<VDK_Label*> _mLabels;

    /**
     * @brief Vector con todos los VDK_Label que se han creado para borrarse posteriormente
     */
    std::vector<VDK_Slider*> _mSliders;

    /**
     * @brief Vector con todos los VDK_Button que se han creado para borrarse posteriormente
     */
    std::vector<VDK_Button*> _mButtons;

    /**
     * @brief Void al que se llama para eliminar todos los elementos de UI generados
     */
    void deleteAllElements();

    /**
     * @brief Vector creado para ayudar con la destruccion del componente de slider
     */
    std::vector<VDK_Panel*> _funnySliderPanels;
};
}

#endif