#pragma once

#ifndef LIGHT_WRAPPER_H
#define LIGHT_WRAPPER_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/Component.h"

namespace Ogre
{
class Light;
class SceneNode;
   enum LightTypes
   {
    LT_POINT = 0, // Definido para que sea el valor por defecto
   };
}

namespace vdk_EC
{

}

namespace vdk_basic_components
{
/*
 *   @brief Struct que contiene los parámetros de atenuación de la luz.
 *   @details La atenuación de la luz se calcula con la fórmula 1.0 / (constant + linear * d +
 * quadratic * d^2)
 *  @param range Rango de la luz. Cuanto más grande, más lejos llega la luz.
 *  @param constant Constante de atenuación. No depende de la distancia.
 *  @param linear Lineal de atenuación. Depende de la distancia, aumenta la atenuación de manera lineal 
 *   (la distancia no afecta a la intensidad de cambio atenuación)
 *  @param quadratic Cuadrática de atenuación. Depende de la distancia, aumenta la atenuación de manera cuadrática 
 *   (cuanto más lejos, más drástico el cambio de atenuación)
 */
struct LightAttenuation
{
    float range = 1000.0f;
    float constant = 1.0f;
    float linear = 0.0f;
    float quadratic = 0.0f;
};

/*
 * @brief Struct que contiene los valores de color RGB.
 * @param red Valor de rojo (0-1).
 * @param green Valor de verde (0-1).
 * @param blue Valor de azul (0-1).
 */
struct RGBColor
{
    float red = 1.0f;
    float green = 1.0f;
    float blue = 1.0f;
};

/*
 * @brief Struct que contiene los parámetros de la luz de tipo spotlight.
 * @param innerAngle Ángulo interior de la luz.
 * @param outerAngle Ángulo exterior de la luz.
 * @param falloff Factor de atenuación de la luz.
 */
struct SpotLightParams
{
    float innerAngle = 30.0f;
    float outerAngle = 40.0f;
    float falloff = 1.0f;
};


VDK_API class LightComponent : public vdk_EC::Component
{

public:
   /*
    * @brief constructor por defecto. Setea el tipo de componente a Light, y genera un UID.
    * Setea el tipo de luz a PointLight por defecto, con una intensidad de 1, y crea un nuevo nodo de escena para la luz.
   */
    VDK_API LightComponent();
   

    /*
     * @brief constructor con parametros. Setea el tipo de componente a Light, y genera un UID.
    * @param lightType Tipo de luz a crear. A elegir entre LT_POINT (por defecto), LT_DIRECTIONAL, LT_SPOTLIGHT
    * @param attenuation Struct con los parámetros de atenuación de la luz, en orden: range,
    * constant, linear, quadratic. Cuenta con valores por defecto: 1000, 1, 0, 0.
    */
    /*
    VDK_API LightComponent(Ogre::LightTypes lightType = Ogre::LightTypes::LT_POINT,
                           LightAttenuation attenuation);
    */



   /*
    * @brief destructor por defecto. Elimina la luz y el nodo de escena.
    */
    VDK_API ~LightComponent();


   /*
    * @brief Cambia el tipo de luz.
    * @param lightType Tipo de luz a elegir entre LT_POINT, LT_DIRECTIONAL, LT_SPOTLIGHT
    */
    VDK_API void setLightType(Ogre::LightTypes lightType)
    {
        _lightType = lightType;
        refreshLight();
    }

   /*
    * @brief Cambia los parámetros de atenuación de la luz.
    * @param attenuation Struct con los parámetros de atenuación de la luz, en orden: range,
    * constant, linear, quadratic. Cuenta con valores por defecto: 1000, 1, 0, 0.
    */
    VDK_API void setAttenuation(LightAttenuation attenuation)
    {
        _attenuation = attenuation;
        refreshLight();
    }

    /*
    *   @brief Cambia el color de difusión de la luz.
    *   @param red Valor de rojo (0-1).
    *   @param green Valor de verde (0-1).
    *   @param blue Valor de azul (0-1).
    */

    VDK_API void setDiffuseColor(float red, float green, float blue)
    { 
        _diffuseColor = {red, green, blue};
        refreshLight();
    }

    /*
     *  @brief Cambia el color de especular de la luz.
     *  @param red Valor de rojo (0-1).
     *  @param green Valor de verde (0-1).
     *  @param blue Valor de azul (0-1).
     */

    VDK_API void setSpecularColor(float red, float green, float blue)
    {
        _specularColor = {red, green, blue};
        refreshLight();
    }

    /*
     * @brief Configura los parametros de la luz de tipo spotlight. Solo se aplica a este tipo de luz.
     * @param innerAngle Ángulo interior de la luz.
     * @param outerAngle Ángulo exterior de la luz.
     * @param falloff Factor de atenuación de la luz.
     */
    
    VDK_API void setSpotLightParams(float innerAngle, float outerAngle, float falloff)
    {
        _spotLightParams = {innerAngle, outerAngle, falloff};
        refreshLight();
    }

    /*
     * @brief Activa o desactiva la luz.
     * @param active True para activar la luz, false para desactivarla.
     */

    VDK_API void setActive(bool active) {
        _active = active;
        refreshLight();
    }


    /*
     * @brief Activa o desactiva las sombras de la luz.
     * @param castShadows True para activar las sombras, false para desactivarlas.
     */

    VDK_API void setCastShadows(bool castShadows)
    {
        _castShadows = castShadows;
        refreshLight();
    }




   // virtual void update override();

private:

    /*
     * @brief Actualiza la luz con los parámetros actuales. Se llama al crear la luz y al cambiar
     * sus parámetros.
     */
    VDK_API void refreshLight();


   Ogre::Light *_light = nullptr;
   Ogre::SceneNode *_lightSceneNode = nullptr;
   Ogre::LightTypes _lightType = Ogre::LightTypes::LT_POINT;
   SpotLightParams _spotLightParams;
   LightAttenuation _attenuation;
   RGBColor _diffuseColor;
   RGBColor _specularColor;
   bool _active = true;
   bool _castShadows = false;


};

}

#endif
