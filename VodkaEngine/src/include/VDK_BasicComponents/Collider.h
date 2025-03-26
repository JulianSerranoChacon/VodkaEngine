#pragma once
#ifndef COLLIDER_H
#define COLLIDER_H

#include <PxSimulationEventCallback.h>
#include <vector>

#include "Katernion.h"
#include "VDK_EC/Scene.h"
#include "VDK_Physics/PhysicDefs.h"
#include "Vektor.h"

// #include "PxRigidBody.h"

// incluir macros de exportacion/importacion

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

class Collider : public vdk_EC::Component
{
public:
    Collider();
    ~Collider();

    void awake() override;

    void createCollider(const vdk_Utils::Vektor3 &pos, const vdk_Utils::Katernion &rot,
                        const ShapeData &form, const MaterialData &material, bool isTrigger);

    void initSerializedFields(
        std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;

    /**
     * @brief cambia el material del shape asociado al collider
     */
    void setMaterial(physx::PxMaterial *material);

    /**
     * @brief Actualiza la escala del collider
     * @param scale
     */
    void scale(vdk_Utils::Vektor3 scale);

    /**
     * @brief Cambia el rigidbody al que esta asignado el collider
     * @param act 
     */
    void changeRigidBody(physx::PxRigidActor* act);

    void setTrigger(bool trigger);

    bool isTrigger() const{ return _trigger; }

private:
    VDK_API void manageCollision(const vdk_physics::CollisionData &coll);

    physx::PxRigidActor *_mActor;
    physx::PxMaterial *_mMaterial;

    bool _trigger = false;

    // puente seguramente tempolar
    friend vdk_main::EngineCore;
    friend vdk_physics::Rigidbody;
};

} // namespace vdk_physics
#endif // !COLLIDER_H