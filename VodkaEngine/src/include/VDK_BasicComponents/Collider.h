#pragma once
#ifndef COLLIDER_H
#define COLLIDER_H

// incluir macros de exportacion/importacion
#include <PxSimulationEventCallback.h>

#include "Katernion.h"
#include "VDK_EC/Scene.h"
#include "VDK_Physics/PhysicDefs.h"
#include "Vektor.h"

// #include "PxRigidBody.h"


/** \addtogroup Fisica
*  @{
*/

namespace physx
{
class PxRigidActor;
class PxRigidDynamic;
class PxRigidStatic;
class PxPhysics;
class PxScene;
class PxMaterial;
class PxShape;
} // namespace physx

namespace vdk_main
{
class EngineCore;
}

namespace vdk_physics
{
class RigidBody;

/**
 * @brief Encargado de informar de los contactos fisicos al resto de componentes en el GameObject al que este asociado
 * 
 * 
 * Ejemplo formato para LUA:
 * 
 * ``` LUA
 * className = "class vdk_physics::Collider",
 * isEnable = true,
 * id = ---,
 * initializationVariables = {
 *     trigger = {name = "isTrigger", value = false, type0 = "bool"},
 *     shape = {
 *         name = "shapeData", 
 *         value = { 
 *             {name = "type", value = 0, type0 = "int"},
 *             {name = "hx", value = 1, type0 = "float"},
 *             {name = "hy", value = 1, type0 = "float"},
 *             {name = "hz", value = 1, type0 = "float"}
 *         }, 
 *         type0 = "struct"
 *     },                        
 *     
 *     material ={
 *         name = "materialData", 
 *         value = { 
 *             {name = "staticFriction", value = 1, type0 = "float"},
 *             {name = "dynamicFriction", value = 1, type0 = "float"},
 *             {name = "restitution", value = 1, type0 = "float"}
 *         }, 
 *         type0 = "struct"
 *     },
 *     int = {name = "collisionLayer", value = 0, type0 = "int"} 
 * }
 * ```
 * 
 * El struct shape varia su formatdo dependiendo de que geometria represente (mirar ShapeData)
 **/
class Collider : public vdk_EC::Component
{
public:
    Collider();
    ~Collider();

    // Heredado de Component
    void awake() override;

    void initSerializedFields(
        std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;

    /**
     * @brief Cambia el material del shape asociado al collider
     */
    void setMaterial(physx::PxMaterial *material);

    /**
     * @brief Actualiza la escala del collider
     * @param scale
     */
    void scale(vdk_Utils::Vektor3 scale);

    /**
     * @brief Cambia el comportamiento del collider para ser trigger o collider
     * @param trigger Indica si va a ser trigger
     */
    void setTrigger(bool trigger);

    /**
     * @brief Indica si el collider es trigger
     * @return Valor de _trigger
     */
    bool isTrigger() const { return _trigger; }

    /**
     * @brief Metodo que debe ser llamado antes de la actualizaci�n de las fisicas
     */
    VDK_API void updatePhysicTransform();

    /**
     * @brief Metodo que debe ser llamado despues de la actualizaci�n de las fisicas
     */
    VDK_API void updateTrasform();

    VDK_API void onDestroy() override ;

private:

    void createCollider(const ShapeData &form, const MaterialData &material, bool isTrigger, int collisionLayer);

    physx::PxRigidActor *_mActor = nullptr;
    physx::PxMaterial *_mMaterial = nullptr;

    bool _trigger = false;

    // puente seguramente tempolar
    friend vdk_main::EngineCore;
    friend vdk_physics::RigidBody;
};

} // namespace vdk_physics
#endif // !COLLIDER_H