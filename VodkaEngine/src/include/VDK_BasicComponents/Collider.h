#pragma once
#ifndef COLLIDER_H
#define COLLIDER_H

#include <PxSimulationEventCallback.h>
#include <vector>

#include "VDK_EC/Scene.h"
#include "VDK_Physics/PhysicDefs.h"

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

class Collider : public vdk_EC::Component
{
public:
    Collider();
    ~Collider();

    void createCollider(const ShapeData& form,const MaterialData& material, bool isTrigger);

    void initSerializedFields(
        std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override
    {
    }

    /**
     * @brief cambia el material del shape asociado al collider
     */
    void setMaterial(physx::PxMaterial *material);

private:
    VDK_API void manageCollision(const vdk_physics::CollisionData &coll);

    physx::PxRigidActor * _mActor;
    physx::PxMaterial *_mMaterial;
    vdk_physics::ShapeData _shape;

    bool trigger = false;

    friend vdk_main::EngineCore;
};

} // namespace vdk_physics
#endif // !COLLIDER_H