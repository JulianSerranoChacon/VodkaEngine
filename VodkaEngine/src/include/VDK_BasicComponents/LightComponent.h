#pragma once

#ifndef LIGHT_WRAPPER_H
#define LIGHT_WRAPPER_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/Component.h"
#include "Vektor.h"

namespace Ogre
{
class Light;

class SceneNode;
} // namespace Ogre

namespace vdk_EC
{
class Transform;
}

namespace vdk_Utils
{
class Vektor3;
class Katernion;
}

namespace vdk_basic_components
{
/**
 *   @brief Struct que contiene los par�metros de atenuaci�n de la luz.
 *   @details La atenuaci�n de la luz se calcula con la f�rmula 1.0 / (constant + linear * d +
 * quadratic * d^2)
 *  @param range Rango de la luz. Cuanto m�s grande, m�s lejos llega la luz.
 *  @param constant Constante de atenuaci�n. No depende de la distancia.
 *  @param linear Lineal de atenuaci�n. Depende de la distancia, aumenta la atenuaci�n de manera
 * lineal (la distancia no afecta a la intensidad de cambio atenuaci�n)
 *  @param quadratic Cuadr�tica de atenuaci�n. Depende de la distancia, aumenta la atenuaci�n de
 * manera cuadr�tica (cuanto m�s lejos, m�s dr�stico el cambio de atenuaci�n)
 */
struct LightAttenuation
{
    float range = 1000.0f;
    float constant = 1.0f;
    float linear = 0.0f;
    float quadratic = 0.0f;
};

/**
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

/**
 * @brief Struct que contiene los par�metros de la luz de tipo spotlight.
 * @param innerAngle �ngulo interior de la luz.
 * @param outerAngle �ngulo exterior de la luz.
 * @param falloff Factor de atenuaci�n de la luz.
 */
struct SpotLightParams
{
    float innerAngle = 30.0f;
    float outerAngle = 40.0f;
    float falloff = 1.0f;
};

/**
 * @brief Struct que contiene los par�metros de la luz de tipo rectangular.
 */

struct RectLightParams
{
    float width = 1.0f;
    float height = 1.0f;
};

/**
 * @brief Componente que a�ade una fuente de luz a la posici�n del gameObject que esta asignado, va
 con transform.
 * Hay diferentes m�tods que cambian par�metros en ejecuci�n, como el color, la atenuaci�n, el tipo
 de luz, etc.
    @note Puede crearse una luz sin nunguna varaible inicializada: se crear� una luz de tipo SPOT,
 activada y con sombras por defecto.

 PLANTILLA LIGHT_COMPONENT:
 ```LUA
   className = "class vdk_basic_components::LightComponent",
   isEnable = true,
   id = 1,
   initializationVariables = {
                       {name = "lightType", value = "SPOT", type0="string"}, --POINT, DIRECTIONAL.
   SPOT, RECT {name = "active", value = true, type0="bool"}, {name = "castShadows", value = true,
   type0="bool"}, {name = "direction", value = {0.0, 0.0, -1.0}, type0="vector", type1="float"},
                       {name = "spotLightParams", value = {0.0, 0.0, 0.0}, type0="vector",
   type1="float"}, {name = "diffuseColor", value = {1.0, 0.5, 0.0}, type0="vector", type1="float"},
                       {name = "specularColor", value = {1.0, 0.5, 0.0}, type0="vector",
   type1="float"}, {name = "attenuation" , value = {1.0, 0.0, 0.0, 0.0}, type0="vector",
   type1="float"}
   }
```
*/
VDK_API class LightComponent : public vdk_EC::Component
{

public:


    //TODO: implementar constructor por copia, se usa en el instantiate, asi que debe
    //ser una copia profunda generando un nuevo objeto en el motor de tecnologia correspondiente si es necesario
    //LightComponent(const LightComponent& other) = default;

    virtual Component* clone() const override { 
        return new LightComponent(*this); 
    }

    //TODO: implementar onSceneChange, al igual que en el constructor por copia, se debe tener en cuenta 
    //la gestion en la escena de los motores de tecnologia y si es necesario hacer una copia profunda y destruir la instancia original
    //void onSceneChange(const vdk_EC::Scene* scene) override;


    /**
     * @brief Cambia el tipo de luz.
     * @param lightType Tipo de luz a elegir entre LT_POINT, LT_DIRECTIONAL, LT_SPOTLIGHT
     */
    VDK_API void setLightType(uint8_t lightType);

    /**
     * @brief Cambia los par�metros de atenuaci�n de la luz.
     * @param attenuation Struct con los par�metros de atenuaci�n de la luz, en orden: range,
     * constant, linear, quadratic. Cuenta con valores por defecto: 1000, 1, 0, 0.
     */
    VDK_API void setAttenuation(LightAttenuation attenuation);

    /**
     * @brief Apunta la luz hacia una posici�n.
     * @param pos Posici�n a la que apuntar.
     */
    VDK_API void pointAt(vdk_Utils::Vektor3 dir);

    /**
     *   @brief Cambia el color de difusi�n de la luz.
     *   @param red Valor de rojo (0-1).
     *   @param green Valor de verde (0-1).
     *   @param blue Valor de azul (0-1).
     */

    VDK_API void setDiffuseColor(float red, float green, float blue);

    /**
     *  @brief Cambia el color de especular de la luz.
     *  @param red Valor de rojo (0-1).
     *  @param green Valor de verde (0-1).
     *  @param blue Valor de azul (0-1).
     */

    VDK_API void setSpecularColor(float red, float green, float blue);

    /**
     * @brief Configura los parametros de la luz de tipo spotlight. Solo se aplica a este tipo de
     * luz.
     * @param innerAngle �ngulo interior de la luz.
     * @param outerAngle �ngulo exterior de la luz.
     * @param falloff Factor de atenuaci�n de la luz.
     */

    VDK_API void setSpotLightParams(float innerAngle, float outerAngle, float falloff);

    /**
     * @brief Activa o desactiva la luz.
     * @param active True para activar la luz, false para desactivarla.
     */

    VDK_API void setActive(bool active);

    /**
     * @brief Activa o desactiva las sombras de la luz.
     * @param castShadows True para activar las sombras, false para desactivarlas.
     */

    VDK_API void setCastShadows(bool castShadows);

    // OVERRIDES DE COMPONENTE

    void update() override;

    void awake() override;

    void start() override;

    void onDestroy() override;

	void onEnable() override;
	void onDisable() override;

    // LightComponent* clone() override;

    void initSerializedFields(
        std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;


private:
    /*
     * @brief Actualiza la luz con los par�metros actuales. Se llama al crear la luz y al cambiar
     * sus par�metros. Contiene l�gica para el uso de LT_SPOTLIGHT.
     */
    VDK_API void refreshLight();

    // Variables de la clase
    vdk_EC::Transform *_transform;

    Ogre::Light *_light = nullptr;
    Ogre::SceneNode *_lightSceneNode = nullptr;
    uint8_t _lightType = 0;
    vdk_Utils::Vektor3 _direction;
    SpotLightParams _spotLightParams;
    RectLightParams _rectLightParams;
    LightAttenuation _attenuation;
    RGBColor _diffuseColor;
    RGBColor _specularColor;
    bool _active = true;
    bool _castShadows = false;
};

} // namespace vdk_basic_components

#endif
