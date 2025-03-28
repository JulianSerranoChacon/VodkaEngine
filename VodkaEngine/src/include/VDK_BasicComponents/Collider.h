#pragma once
#ifndef COLLIDER_H
#define COLLIDER_H

// incluir macros de exportacion/importacion
#include <PxSimulationEventCallback.h>
#include <vector>

#include "Katernion.h"
#include "VDK_EC/Scene.h"
#include "VDK_Physics/PhysicDefs.h"
#include "Vektor.h"
#include "RigidBody.h" //Luis, esto no me gusta mucho pero si lo quito no reconoce RigidBody como parte de
                       // vdk_physics en la linea donde lo haces friend de Collider

// #include "PxRigidBody.h"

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
class Rigidbody;

/**
 * @brief
 */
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
     * @brief Metodo que debe ser llamado antes de la actualización de las fisicas
     */
    void updatePhysicTransform();

    /**
     * @brief Metodo que debe ser llamado despues de la actualización de las fisicas
     */
    void updateTrasform();

private:
    VDK_API void manageCollision(const vdk_physics::CollisionData &coll);

    void createCollider(const ShapeData &form, const MaterialData &material, bool isTrigger);

    physx::PxRigidActor *_mActor;
    physx::PxMaterial *_mMaterial;

    bool _trigger = false;

    // puente seguramente tempolar
    friend vdk_main::EngineCore;
    friend vdk_physics::RigidBody;
};

} // namespace vdk_physics
#endif // !COLLIDER_H