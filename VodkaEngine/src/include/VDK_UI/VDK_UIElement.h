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

#include "string"

namespace Ogre {
    class OverlayElement;
}

namespace vdk_UI
{
/**
 * @brief Clase base de la que heredan los principales elementos de UI
 */
VDK_API class VDK_UIElement
{
public:

    virtual ~VDK_UIElement();
    
    /**
     * @brief Metodo para setear la posicion de un elemento de UI en la pantalla 
       en funcion de la resolucion.
     * @param left indica la posición que tendra, de izquierda a derecha y de 0 a 1
     * en funcion de la resolucion.
     * @param top indica la posición que tendra, de arriba a abajo y de 0 a 1
     * en funcion de la resolucion.
     */
    VDK_API virtual void setPosition(float left, float top);

    /**
     * @brief  Metodo para setear las dimensiones de un elemento de UI en la pantalla 
       en funcion de la resolucion.
     * @param widht Ancho del elemento.
     * @param height Alto del elemento.
     */
    VDK_API virtual void setDimensions(float widht, float height);

     /**
    * @brief  Metodo para recibir la altura de un elemento de UI en la pantalla
      en funcion de la resolucion.
    */
    VDK_API virtual float getHeight();

    /**
    * @brief  Metodo para recibir la anchura de un elemento de UI en la pantalla
      en funcion de la resolucion.
    */
    VDK_API virtual float getWidth();

    /**
    * @brief  Metodo para recibir el punto más a la izquierda del elemento de UI
      en la pantalla en funcion de la resolucion.
    */
    VDK_API virtual float getLeft();

    /**
    * @brief  Metodo para recibir el punto más alto del elemento de UI en la 
      pantalla en funcion de la resolucion.
    */
    VDK_API virtual float getTop();

    /**
     * @brief Metodo para mostrar un elemento, aunque es recomendable registrar un overlay 
     y mostrarlo en vez del elemento.
     */
    VDK_API virtual void show();

    /**
     * @brief Metodo para setear un material a un elemento, 
     recomendable si se quiere crear un panel con una imagen de fondo.
     * @param name 
     */
    VDK_API virtual void setMaterialName(std::string name);


    /**
     * @brief Metodo para ocultar un elemento
     y mostrarlo en vez del elemento.
     */
    VDK_API virtual void hide();


protected:

    Ogre::OverlayElement *elem = nullptr;
    
    // sin esto se rompería la encapsulación del contenedor,
    // ya que al añadir un hijo necesitas acceder a Ogre::OverlayElement *elem;.
    friend class VDK_UIContainer;
};
} // namespace vdk_UI

#endif