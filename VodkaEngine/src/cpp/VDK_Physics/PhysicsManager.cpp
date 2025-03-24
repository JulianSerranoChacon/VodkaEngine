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


vdk_physics::PhysicsManager *vdk_physics::PhysicsManager::_instance = nullptr;


vdk_physics::PhysicsManager *vdk_physics::PhysicsManager::getInstance()
{
    return _instance;
}

void vdk_physics::PhysicsManager::init()
{
    if(_instance == nullptr)
    {
        _instance = new PhysicsManager();

        PX_UNUSED(true);

        _instance->_foundation = PxCreateFoundation(PX_PHYSICS_VERSION, gAllocator, gErrorCallback);
        if(!_instance->_foundation)
        {
            vdk_debug::error("Fallo al inicializar foundation");
        }

        _instance->_physics = PxCreatePhysics(PX_PHYSICS_VERSION, *_instance->_foundation,
                                              physx::PxTolerancesScale(), true);
        if(!_instance->_physics)
        {
            vdk_debug::error("Fallo al inicializar Physx");
        }

        _instance->_dispatcher = physx::PxDefaultCpuDispatcherCreate(2);
        // inicializaciones necesarias...
    }
}




void vdk_physics::PhysicsManager::close()
{

    for(auto sc : _instance->_scenes)
    {
        sc.second->release();
    }
    _instance->_dispatcher->release();
    _instance->_physics->release();
    _instance->_foundation->release();
}

void vdk_physics::PhysicsManager::initPhysics()
{
    PX_UNUSED(true);

    _foundation = PxCreateFoundation(PX_PHYSICS_VERSION, gAllocator, gErrorCallback);
    if(!_foundation)
    {
        vdk_debug::error("Fallo al inicializar foundation");
    }


    _physics = PxCreatePhysics(PX_PHYSICS_VERSION, *_foundation, physx::PxTolerancesScale(), true);
    if(!_physics)
    {
        vdk_debug::error("Fallo al inicializar Physx");
    }


    _dispatcher = physx::PxDefaultCpuDispatcherCreate(2);
}

void vdk_physics::PhysicsManager ::updatePhyscis(bool interactive, double t)
{
    PX_UNUSED(interactive);

    for(auto sc : _scenes)
    {
        //TODO transform sync

        sc.second->simulate(t);
        sc.second->fetchResults(true);
        
        //TODO transform sync

    }
}

void vdk_physics::PhysicsManager::cleanupPhysics(bool interactive)
{
    PX_UNUSED(interactive);
    // -----------------------------------------------------
    for(auto sc : _scenes)
    {
        sc.second->release();
    }
    _dispatcher->release();
    // -----------------------------------------------------
    _physics->release();
    _foundation->release();
}

VDK_API void vdk_physics::PhysicsManager::createPhysicScene(const SceneId &id)
{
    physx::PxSceneDesc sceneDesc(_physics->getTolerancesScale());
    sceneDesc.gravity = physx::PxVec3(0.f, 9.8f, 0.0f);
    sceneDesc.cpuDispatcher = _dispatcher;
    sceneDesc.filterShader = physx::PxDefaultSimulationFilterShader;
    // sceneDesc.simulationEventCallback = &gContactReportCallback;
    _scenes.insert(std::pair(id, _physics->createScene(sceneDesc)));
}

VDK_API void vdk_physics::PhysicsManager::freePhysicScene(const SceneId &id)
{
    _scenes[id]->release();
    _scenes.erase(id);
}

VDK_API physx::PxRigidActor *
vdk_physics::PhysicsManager::createDinamicRigidbody(const ShapeData &data)
{
    physx::PxRigidDynamic *rigDin = _physics->createRigidDynamic(physx::PxTransform());
    physx::PxShape *shape = createShape(data);
    rigDin->attachShape(*shape);
    // dejamos la responsabilidad de la memoria de la forma en el rigid body
    shape->release();
    return rigDin;
}

VDK_API physx::PxRigidActor *
vdk_physics::PhysicsManager::createStaticRigidbody(const ShapeData &data)
{
    physx::PxRigidStatic *rigDin = _physics->createRigidStatic(physx::PxTransform());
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
    physx::PxRigidStatic * rigStatic = _physics->createRigidStatic(actor->getGlobalPose());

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
    physx::PxRigidDynamic *rigDyn = _physics->createRigidDynamic(actor->getGlobalPose());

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

    shape = _physics->createShape(geom, *_physics->createMaterial(material.staticFriction,
                                                                  material.dynamicFriction,
                                                                  material.restitution));
    return shape;
}

// vdk_physics::RigidBody* vdk_physics::PhysicsManager::createRigidBodyDynamic(std::vector<float>
// pos, std::vector<float> geoB, float mass)
//{
//	vdk_physics::RigidBody* solidoDinamico = new vdk_physics::RigidBody();
//	solidoDinamico->createRigidBody(vdk_physics::RigidBodyType::DYNAMIC, scene_, _physics, gMaterial,
// pos, geoB, mass); 	return solidoDinamico;
//	//solidoDinamico = _physics->createRigidDynamic(physx::PxTransform(0, 0, 0));
//
//	////solidoDinamico->setLinearVelocity({ 0,0,0 });
//	////solidoDinamico->setAngularVelocity({ 0,0,0 });
//
//	//PxShape* shape = _physics->createShape(physx::PxBoxGeometry(10, 10, 10), *gMaterial);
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
//	solidoEstatico->createRigidBody(vdk_physics::RigidBodyType::STATIC, scene_, _physics, gMaterial,
//{ 0,-40,0 }, { 100,10,100 }, 0); 	return solidoEstatico;
//	/*solidoEstatico = _physics->createRigidStatic(physx::PxTransform(0, -40, 0));
//	PxShape* shape2 = _physics->createShape(physx::PxBoxGeometry(10, 10, 10), *gMaterial);
//	solidoEstatico->attachShape(*shape2);
//	scene_->addActor(*solidoEstatico);*/
// }
