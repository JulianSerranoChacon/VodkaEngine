#pragma once
#ifndef PHYSIC_DEFS_H
#define PHYSIC_DEFS_H

#include "Vektor.h"
#include "Katernion.h"

/** \addtogroup Fisica
*  @{
*/
//Como utilizamos mascaras de 32 bits para las capas de colision solo podemos tener 32 capas
#define MAX_NUM_COLLISION_LAYERS 32 

namespace vdk_physics
{

using SceneId = std::optional<std::string>;

enum class RigidBodyType { DYNAMIC, STATIC };

/**
 * @brief Clasificacion de los ejes de rotacion o movimiento
 */
enum class PhysicAxes {
    /**
     * @brief Eje X
     */
    X,
    /**
     * @brief Eje Y
     */
    Y,
    /**
     * @brief Eje Z
     */
    Z
};

/**
 * @brief Clasificacion de las formas de la mallas de colision
 */
enum class ShapeType {
    /**
     * @brief Forma de caja
     */
    BOX,
    /**
     * @brief Forma de esfera
     */
    SPHERE,
    /**
     * @brief Forma de capsula
     */
    CAPSULE
};


enum class CollisonType { 
    COLLISON_ENTER, 
    COLLISON_EXIT, 
    TRIGGER_ENTER, 
    TRIGGER_EXIT 
};

/**
 * @brief Forma en la que se aplicara la fuerza
 */
enum class ForceType {
    /**
     * @brief  parameter has unit of mass * length / time^2, i.e., a force
     */
    FORCE,
    /**
     * @brief parameter has unit of mass * length / time, i.e., force * time
     */
    IMPULSE,
    /**
     * @brief parameter has unit of length / time, i.e., the effect is mass independent: a velocity change.
     */
    VELOCITY_CHANGE,
    /**
     * @brief parameter has unit of length/ time^2, i.e., an acceleration. 
     * It gets treated just like a force except the mass is not divided out before integration.
     */
    ACCELERATION
};


/**
 * @brief Datos para crear las mallas de colison
 *
 * Se debe tratar como una union
 */
struct ShapeData
{
    /**
     * @brief Tipo de la figura a describir
     */
    ShapeType type = ShapeType::BOX;

    union
    {
        /**
         * @brief Se describe con las distancias del centro de la caja hasta cada uno de los
         * extremos (hx,hy,hz)
         */
        struct
        {
            float hx = 1;
            float hy = 1;
            float hz = 1;
        } box;

        /**
         * @brief Se describe con el radio de la esfera correspondiente
         */
        struct
        {
            float radious = 1;
        } sphere;

        /**
         * @brief Se describe con un radio (de las esferas) y
         * la mitad de la distnacia los centros de las esferas
         */
        struct
        {
            float radious = 1;
            float halfHeight = 1;
        } capsule;
    };

    ShapeData() {}
};

/**
 * @brief Datos para la creacion de materiales fisicos
 */
struct MaterialData
{
    float staticFriction = 1.f;
    float dynamicFriction = 1.f;
    float restitution = 1.f;
};


//NOTA: los tipos d uint32_t 
/**
 * @brief Datos necesarios para que un collider pueda generar un objeto Collision
 */
struct CollisionData
{
    /**
     * @brief Tipo de colison
     */
    CollisonType type;
    /**
     * @brief Identificador de la escena en la que ocurre la colison
     */
    SceneId sceneId;
    /**
     * @brief Identificador del objeto base de la colison
     */
    uint32_t objectUid;
    /**
     * @brief Identificador del objeto con el que se colisona
     */
    uint32_t otherUid;
    /**
     * @brief Velocidad lineal del objeto entrante
     */
    vdk_Utils::Vektor3 linearVelocity;
    /**
     * @brief Velocidad angular del objeto entrante
     */
    vdk_Utils::Vektor3 angularVelocity;
};

/**
 * @brief Datos que devuelve el hit de un Raycast
 */
struct RaycastHitData
{
    /**
    * @brief Posicion en el mundo en la que el raycast ha hecho hit
    */
    vdk_Utils::Vektor3 position;
    /**
    * @brief Vector normal de la superficie en el punto que el raycast ha hecho hit
    */
    vdk_Utils::Vektor3 normal;
    /**
    * @brief Distancia al punto en el que el raycast ha hecho hit
    */
    float distance;
    /**
     * @brief Identificador del objeto con el que el raycast ha hecho hit
     */
    uint32_t objectUid;
};
}


#endif