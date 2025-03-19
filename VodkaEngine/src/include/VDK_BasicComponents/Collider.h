#pragma once
#ifndef COLLIDER_H
#define COLLIDER_H

// incluir macros de exportacion/importacion
#include "../VDK_EC/Component.h"
#include "PxRigidBody.h"
#include <vector>

namespace vdk_physics
{


    class PxRigidActor;
    class PxRigidDynamic;
    class PxRigidStatic;
    class PxPhysics;
    class PxScene;
    class PxMaterial;
    class PxShape;

    enum class ShapeType;

    class Collider : public vdk_EC::Component
    {
    public:
        Collider();
        ~Collider();

        void createCollider(ShapeType form, physx::PxScene* scene, physx::PxPhysics* physics,
            physx::PxMaterial* material);

        void initSerializedFields(
            std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override
        {
        }

        /**
         * @brief cambia el material del collider
         */
        void setMaterial(physx::PxMaterial* material);

        physx::PxShape* getShape();

    private:
        physx::PxShape* shape;
        physx::PxMaterial* mMaterial;
        ShapeType bodyForm;
    };

} // namespace vdk_physics
#endif // !COLLIDER_H