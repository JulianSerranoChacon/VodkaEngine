#include "Collider.h"

#include <ctype.h>
#include <list>
#include <vector>

#include <PxPhysicsAPI.h> //Se quitara despues, ahora es para ver si funciona
#include <extensions/PxRigidBodyExt.h>

#include <PxMaterial.h>
#include <PxPhysics.h>
#include <PxRigidActor.h>
#include <PxScene.h>

#include "VDK_EC/GameObject.h"
#include "VDK_Physics/PhysicsManager.h"
#include "Vektor.h"

vdk_physics::Collider::Collider() : Component()
{
}

vdk_physics::Collider::~Collider()
{
}

void vdk_physics::Collider::createCollider(const vdk_physics::ShapeData &form,
                                           const vdk_physics::MaterialData &material,
                                           bool isTrigger)
{
    vdk_physics::PhysicsManager *phMan = vdk_physics::PhysicsManager::getInstance();

    _mActor = phMan->createStaticRigidbody();

    _mActor->userData = (void*) getGameObject()->getUId();

    _shape = form;

    // creacion de la forma correspondiente
    physx::PxShape *shape = phMan->createShape(form, material);
    // establecemos si es un trigger o no
    shape->setFlag(physx::PxShapeFlag::eSIMULATION_SHAPE, !isTrigger);
    shape->setFlag(physx::PxShapeFlag::eTRIGGER_SHAPE, isTrigger);

    _mActor->attachShape(*shape);
}

void vdk_physics::Collider::setMaterial(physx::PxMaterial *material)
{
    physx::PxShape *shapes;
    _mActor->getShapes(&shapes, _mActor->getNbShapes());

    for(int i = 0; i < _mActor->getNbShapes(); i++)
    {
        shapes[i].setMaterials(&material, 1);
    }
}

void vdk_physics::Collider::manageCollision(const vdk_physics::CollisionData &coll)
{
    //TODO obtener la lista de los componentes para informar del enter o exit pertinente
}


//void vdk_physics::Collider::onContact(const physx::PxContactPairHeader &pairHeader,
//                                      const physx::PxContactPair *pairs, physx::PxU32 nbPairs)
//{
//    // Comprobamos si el contacto el interesa a este collider
//    if(pairHeader.actors[0] == _mActor || pairHeader.actors[1] == _mActor)
//    {
//        physx::PxActor *other =
//            pairHeader.actors[0] == _mActor ? pairHeader.actors[1] : pairHeader.actors[0];
//
//        physx::PxVec3 velocity = other->is<physx::PxRigidDynamic>()
//                                   ? other->is<physx::PxRigidDynamic>()->getLinearVelocity()
//                                   : physx::PxVec3(physx::PxZero);
//
//        physx::PxVec3 angular = other->is<physx::PxRigidDynamic>()
//                                  ? other->is<physx::PxRigidDynamic>()->getAngularVelocity()
//                                  : physx::PxVec3(physx::PxZero);
//
//        if(pairs[0].events & physx::PxPairFlag::eNOTIFY_TOUCH_FOUND)
//        {
//            // OnCollisionEnter
//
//        } else if(pairs[0].events & physx::PxPairFlag::eNOTIFY_TOUCH_LOST)
//        {
//            // OnCollisonExit
//        }
//    }
//}

//void vdk_physics::Collider::onTrigger(physx::PxTriggerPair *pairs, physx::PxU32 count)
//{
//    if(pairs->triggerActor == _mActor)
//    {
//        if(pairs->status == physx::PxPairFlag::eNOTIFY_TOUCH_FOUND)
//        {
//            // OnTriggerEnter
//        } else if(pairs->status == physx::PxPairFlag::eNOTIFY_TOUCH_LOST)
//        {
//            // OnTriggerExit
//        }
//    }
//}