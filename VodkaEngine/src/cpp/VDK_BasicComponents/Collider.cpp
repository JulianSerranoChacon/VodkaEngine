#include "Collider.h"
#include "PxMaterial.h"
#include "PxPhysics.h"
#include "PxRigidActor.h"
#include "PxScene.h"
#include "VDK_Physics/PhysicsManager.h"
#include <PxPhysicsAPI.h> //Se quitara despues, ahora es para ver si funciona
#include <ctype.h>
#include <extensions/PxRigidBodyExt.h>
#include <iostream>
#include <list>
#include <vector>

#include "Vektor.h"

vdk_physics::Collider::Collider() : Component()
{
    bodyForm = vdk_physics::ShapeType::BOX;
}

vdk_physics::Collider::~Collider()
{
}

void vdk_physics::Collider::createCollider(ShapeType form, physx::PxScene *scene,
                                           physx::PxPhysics *physics, physx::PxMaterial *material,
                                           physx::PxRigidActor *actor)
{
    _mActor = actor;
    if(actor == nullptr)
    {
        //TODO crear un rigidbody estatico en su defecto
    }
    bodyForm = form;

    //if(shape)
    //{
    //    mActor->detachShape(*shape);
    //    shape->release();
    //}

    physx::PxShape * shape = nullptr;

    switch(bodyForm)
    {
        case ShapeType::BOX:
        {
            shape = physics->createShape(physx::PxBoxGeometry({10, 10, 10}), *material);
            break;
        }
        case ShapeType::SPHERE:
        {
            shape = physics->createShape(physx::PxSphereGeometry(5), *material);
            break;
        }
        case ShapeType::CAPSULE:
        {
            shape = physics->createShape(physx::PxCapsuleGeometry(5, 5), *material);
            break;
        }
    }
    _mActor->attachShape(*shape);
}

void vdk_physics::Collider::setMaterial(physx::PxMaterial *material)
{
    physx::PxShape *shapes;
    _mActor->getShapes(&shapes,_mActor->getNbShapes());

    for(int i = 0; i < _mActor->getNbShapes(); i++)
    {
        shapes[i].setMaterials(&material, 1);
    }
}

void vdk_physics::Collider::onConstraintBreak(physx::PxConstraintInfo *constraints,
                                              physx::PxU32 count)
{
}

void vdk_physics::Collider::onWake(physx::PxActor **actors, physx::PxU32 count)
{
}

void vdk_physics::Collider::onSleep(physx::PxActor **actors, physx::PxU32 count)
{
}

void vdk_physics::Collider::onContact(const physx::PxContactPairHeader &pairHeader,
                                      const physx::PxContactPair *pairs, physx::PxU32 nbPairs)
{
    // Comprobamos si el contacto el interesa a este collider
    if(pairHeader.actors[0] == _mActor || pairHeader.actors[1] == _mActor)
    {
        physx::PxActor *other =
            pairHeader.actors[0] == _mActor ? pairHeader.actors[1] : pairHeader.actors[0];

        physx::PxVec3 velocity = other->is<physx::PxRigidDynamic>()
                                   ? other->is<physx::PxRigidDynamic>()->getLinearVelocity()
                                   : physx::PxVec3(physx::PxZero);

        physx::PxVec3 velocity = other->is<physx::PxRigidDynamic>()
                                   ? other->is<physx::PxRigidDynamic>()->getAngularVelocity()
                                   : physx::PxVec3(physx::PxZero);

        if(pairs[0].events & physx::PxPairFlag::eNOTIFY_TOUCH_FOUND)
        {
            // OnCollisionEnter
            
        } else if(pairs[0].events & physx::PxPairFlag::eNOTIFY_TOUCH_LOST)
        {
            // OnCollisonExit
        }
    }
}

void vdk_physics::Collider::onTrigger(physx::PxTriggerPair *pairs, physx::PxU32 count)
{
    if(pairs->triggerActor == _mActor)
    {
        if(pairs->status == physx::PxPairFlag::eNOTIFY_TOUCH_FOUND)
        {
            // OnTriggerEnter
        } else if(pairs->status == physx::PxPairFlag::eNOTIFY_TOUCH_LOST)
        {
            // OnTriggerExit
        }
    }
}

void vdk_physics::Collider::onAdvance(const physx::PxRigidBody *const *bodyBuffer,
                                      const physx::PxTransform *poseBuffer,
                                      const physx::PxU32 count)
{
}
