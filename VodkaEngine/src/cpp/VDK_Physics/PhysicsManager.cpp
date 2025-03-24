#include "PhysicsManager.h"

#include <extensions/PxDefaultAllocator.h>
#include <extensions/PxDefaultCpuDispatcher.h>
#include <extensions/PxDefaultErrorCallback.h>
#include <extensions/PxDefaultSimulationFilterShader.h>
#include <extensions/PxRigidBodyExt.h>

#include <foundation/PxFoundation.h>
#include <foundation/PxPhysicsVersion.h>
#include <foundation/PxTransform.h>

#include <common/PxTolerancesScale.h>
#include <geometry/PxBoxGeometry.h>
#include <pvd/PxPvdTransport.h>

#include <PxPhysics.h>
#include <PxScene.h>
#include <PxSceneDesc.h>
#include <pvd/PxPvd.h>

// Esto es para crear objetos en la escena y luego ver su comportamiento, a futuro no estara aqui
#include <PxActor.h>
#include <PxRigidDynamic.h>
#include <PxRigidStatic.h>

#include <filesystem>
#include <iostream>

#include <ctype.h>

#include <vector>

#include <iostream>

#include "RigidBody.h"
#include "DebugMain.h"

physx::PxDefaultAllocator gAllocator;
physx::PxDefaultErrorCallback gErrorCallback;

vdk_physics::PhysicsManager::PhysicsManager()
{
    foundation_ = nullptr;
    physics_ = nullptr;
    dispatcher_ = nullptr;
}

void vdk_physics::PhysicsManager::initPhysics()
{
    PX_UNUSED(true);

    foundation_ = PxCreateFoundation(PX_PHYSICS_VERSION, gAllocator, gErrorCallback);
    if(!foundation_)
    {
        vdk_debug::error("Fallo al inicializar foundation");
    }


    physics_ = PxCreatePhysics(PX_PHYSICS_VERSION, *foundation_, physx::PxTolerancesScale(), true);
    if(!physics_)
    {
        vdk_debug::error("Fallo al inicializar Physx");
    }


    dispatcher_ = physx::PxDefaultCpuDispatcherCreate(2);
}

void vdk_physics::PhysicsManager ::updatePhyscis(bool interactive, double t)
{
    PX_UNUSED(interactive);

    for(auto sc : scenes_)
    {
        sc.second->simulate(t);
        sc.second->fetchResults(true);
    }
}

vdk_physics::PhysicsManager::~PhysicsManager()
{
}

void vdk_physics::PhysicsManager::cleanupPhysics(bool interactive)
{
    PX_UNUSED(interactive);
    // -----------------------------------------------------
    for(auto sc : scenes_)
    {
        sc.second->release();
    }
    dispatcher_->release();
    // -----------------------------------------------------
    physics_->release();
    foundation_->release();
}

VDK_API void vdk_physics::PhysicsManager::createPhysicScene(const SceneId &id)
{
    physx::PxSceneDesc sceneDesc(physics_->getTolerancesScale());
    sceneDesc.gravity = physx::PxVec3(0.f, 9.8f, 0.0f);
    sceneDesc.cpuDispatcher = dispatcher_;
    sceneDesc.filterShader = physx::PxDefaultSimulationFilterShader;
    // sceneDesc.simulationEventCallback = &gContactReportCallback;
    scenes_.insert(std::pair(id, physics_->createScene(sceneDesc)));
}

VDK_API void vdk_physics::PhysicsManager::freePhysicScene(const SceneId &id)
{
    scenes_[id]->release();
    scenes_.erase(id);
}

VDK_API physx::PxRigidActor *
vdk_physics::PhysicsManager::createDinamicRigidbody(const ShapeData &data)
{
    physx::PxRigidDynamic *rigDin = physics_->createRigidDynamic(physx::PxTransform());
    physx::PxShape *shape = createShape(data);
    rigDin->attachShape(*shape);
    // dejamos la responsabilidad de la memoria de la forma en el rigid body
    shape->release();
    return rigDin;
}

VDK_API physx::PxRigidActor *
vdk_physics::PhysicsManager::createStaticRigidbody(const ShapeData &data)
{
    physx::PxRigidStatic *rigDin = physics_->createRigidStatic(physx::PxTransform());
    physx::PxShape *shape = createShape(data);
    rigDin->attachShape(*shape);
    // dejamos la responsabilidad de la memoria de la forma en el rigid body
    shape->release();
    return rigDin;
}

VDK_API void vdk_physics::PhysicsManager::setStaticBody(physx::PxRigidActor *actor) const
{
    if(actor->getType() == physx::PxActorType::eRIGID_STATIC)
        return;

    //crea un rigid static 
    physx::PxRigidStatic * rigStatic = physics_->createRigidStatic(actor->getGlobalPose());

    physx::PxShape *buffer;
    actor->getShapes(&buffer,actor->getNbShapes());

    for(int i = 0; i < actor->getNbShapes(); i++)
    {
        rigStatic->attachShape(buffer[i]);
    }
    
    //eliminamos el rigid body anterior
    actor->release();
}

VDK_API void vdk_physics::PhysicsManager::setDynamicBody(physx::PxRigidActor *actor) const
{
    if(actor->getType() == physx::PxActorType::eRIGID_DYNAMIC)
        return;

    // crea un rigid static
    physx::PxRigidDynamic *rigDyn = physics_->createRigidDynamic(actor->getGlobalPose());

    physx::PxShape *buffer;
    actor->getShapes(&buffer, actor->getNbShapes());

    for(int i = 0; i < actor->getNbShapes(); i++)
    {
        rigDyn->attachShape(buffer[i]);
    }

    // eliminamos el rigid body anterior
    actor->release();
}

VDK_API physx::PxShape *vdk_physics::PhysicsManager::createShape(const ShapeData &data,
                                                                 const MaterialData &material)
{
    physx::PxShape *shape = nullptr;
    physx::PxBoxGeometry aux = physx::PxBoxGeometry();
    physx::PxGeometry &geom = aux;
    switch(data.type)
    {
        case ShapeType::BOX:
            geom = physx::PxBoxGeometry(data.box.hx, data.box.hy, data.box.hz);
            break;
        case ShapeType::CAPSULE:
            geom = physx::PxCapsuleGeometry(data.capsule.radious, data.capsule.halfHeight);
            break;
        case ShapeType::SPHERE:
            geom = physx::PxSphereGeometry(data.sphere.radious);
            break;
        default:
            break;
    }

    shape = physics_->createShape(geom, *physics_->createMaterial(material.staticFriction,
                                                                  material.dynamicFriction,
                                                                  material.restitution));
    return shape;
}

void vdk_physics::PhysicsManager::onContact(const physx::PxContactPairHeader &pairHeader,
                                            const physx::PxContactPair *pairs, physx::PxU32 nbPairs)
{
    bool enter = true;
    if (pairs[0].events & physx::PxPairFlag::eNOTIFY_TOUCH_FOUND) {
        //collision enter
    } else if(pairs[0].events & physx::PxPairFlag::eNOTIFY_TOUCH_LOST)
    {
        //collision exit
    }
}

void vdk_physics::PhysicsManager::onTrigger(physx::PxTriggerPair *pairs, physx::PxU32 count)
{

}

// vdk_physics::RigidBody* vdk_physics::PhysicsManager::createRigidBodyDynamic(std::vector<float>
// pos, std::vector<float> geoB, float mass)
//{
//	vdk_physics::RigidBody* solidoDinamico = new vdk_physics::RigidBody();
//	solidoDinamico->createRigidBody(vdk_physics::RigidBodyType::DYNAMIC, scene_, physics_, gMaterial,
// pos, geoB, mass); 	return solidoDinamico;
//	//solidoDinamico = physics_->createRigidDynamic(physx::PxTransform(0, 0, 0));
//
//	////solidoDinamico->setLinearVelocity({ 0,0,0 });
//	////solidoDinamico->setAngularVelocity({ 0,0,0 });
//
//	//PxShape* shape = physics_->createShape(physx::PxBoxGeometry(10, 10, 10), *gMaterial);
//	//solidoDinamico->attachShape(*shape);
//	////static_cast<physx::PxRigidDynamic*>(solidoDinamico)->;
//	//physx::PxRigidBodyExt::updateMassAndInertia(*solidoDinamico, 0.15);
//	//solidoDinamico->setMass(10);
//	//scene_->addActor(*solidoDinamico);
// }
//
// vdk_physics::RigidBody* vdk_physics::PhysicsManager::createRigidBodyStatic(std::vector<float>
// pos, std::vector<float> geoB)
//{
//	vdk_physics::RigidBody* solidoEstatico = new vdk_physics::RigidBody();
//	solidoEstatico->createRigidBody(vdk_physics::RigidBodyType::STATIC, scene_, physics_, gMaterial,
//{ 0,-40,0 }, { 100,10,100 }, 0); 	return solidoEstatico;
//	/*solidoEstatico = physics_->createRigidStatic(physx::PxTransform(0, -40, 0));
//	PxShape* shape2 = physics_->createShape(physx::PxBoxGeometry(10, 10, 10), *gMaterial);
//	solidoEstatico->attachShape(*shape2);
//	scene_->addActor(*solidoEstatico);*/
// }
