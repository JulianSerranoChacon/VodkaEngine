#pragma once
#ifndef COLLIDER_H
#define COLLIDER_H

#include <PxSimulationEventCallback.h>
#include <vector>

#include "../VDK_EC/Component.h"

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

namespace vdk_physics
{
enum class ShapeType;

class Collider : public vdk_EC::Component, physx::PxSimulationEventCallback
{
public:
    Collider();
    ~Collider();

    void createCollider(ShapeType form, physx::PxScene *scene, physx::PxPhysics *physics,
                        physx::PxMaterial *material, physx::PxRigidActor *actor = nullptr);

    void initSerializedFields(
        std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override
    {
    }

    /**
     * @brief cambia el material del shape asociado al collider
     */
    void setMaterial(physx::PxMaterial *material);

private:
    physx::PxRigidActor *_mActor;
    physx::PxMaterial *_mMaterial;
    ShapeType bodyForm;

    bool trigger = false;

    // Heredado vía PxSimulationEventCallback
    void onConstraintBreak(physx::PxConstraintInfo *constraints, physx::PxU32 count) override;
    void onWake(physx::PxActor **actors, physx::PxU32 count) override;
    void onSleep(physx::PxActor **actors, physx::PxU32 count) override;
    void onContact(const physx::PxContactPairHeader &pairHeader, const physx::PxContactPair *pairs,
                   physx::PxU32 nbPairs) override;
    void onTrigger(physx::PxTriggerPair *pairs, physx::PxU32 count) override;
    void onAdvance(const physx::PxRigidBody *const *bodyBuffer,
                   const physx::PxTransform *poseBuffer, const physx::PxU32 count) override;
};

} // namespace vdk_physics
#endif // !COLLIDER_H