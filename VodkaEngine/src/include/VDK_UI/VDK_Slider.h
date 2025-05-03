#pragma once

#ifndef VDK_SLIDER_H
#define VDK_SLIDER_H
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
class VDK_Panel;


VDK_API enum class FILL_MODE { FILL, RESIZE};
VDK_API enum class DIRECTION { RIGHTTOLEFT, LEFTTORIGHT, DOWNTOUP, UPTODOWN };

VDK_API class VDK_Slider : public VDK_UIContainer
{
public:
    /**
     * @brief Constructora de un VDK_Slider
     * @param name Nombre del elemento
     * @param value Valor del slider
     * @param minValue Valor minimo del slider
     * @param maxValue Valor maximo del slider
     * @param direction Dirección de llenado del slider
     * @param fillMode Modo en el que se llenará el slider
     */
    VDK_Slider(std::string name, float value, float minValue = 0, float maxValue = 1,
        DIRECTION direction = DIRECTION::LEFTTORIGHT/*, FILL_MODE fillMode = FILLMODE::RESIZE*/);

    virtual ~VDK_Slider();

    /**
     * @brief metodo que setea el material que se va a modificar en el slider.
     * @param materialName Nombre del material cargado en Ogre
     * @return 
     */
    VDK_API void setFillabletMaterialName(std::string materialName);

    /**
     * @brief Actualiza el valor del slider y lo redibuja
     * @param value Nuevo valor
     * @return 
     */
    VDK_API void updateValue(float value);

    /**
     * @brief setea el valor maximo y representa de nuevo la UI, el valor del slider
     * se iguala al maximo si es mayor
     * @param maxValue Nuevo valor maximo
     * @return 
     */
    VDK_API void setMaxValue(float maxValue);

    /**
     * @brief Setea el valor minimo y respresenta de nuevo la UI, el valor del slider
     * se iguala al minimo si este es menor
     * @param minValue 
     * @return 
     */
    VDK_API void setMinValue(float minValue);


    /**
     * @brief  Metodo para setear las dimensiones de un elemento de UI en la pantalla
       en funcion de la resolucion. En el slider tambien llama al metodo para
       redimensionar _front
     * @param widht Ancho del elemento.
     * @param height Alto del elemento.
     */
    VDK_API void setDimensions(float widht, float height) override;

private:
    VDK_Panel *_front;    

    float _maxValue;
    float _minValue;
    float _value;

    FILL_MODE _fillMode;
    DIRECTION _direction;

    void updateUI(float ratio);
    void fillUI(float ratio);
    void resizeUI(float ratio);
};
} // namespace vdk_UI

#endif