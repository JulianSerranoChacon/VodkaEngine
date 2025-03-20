#include "PhysicsManager.h"

#include <extensions/PxDefaultAllocator.h>
#include <extensions/PxDefaultErrorCallback.h>
#include <extensions/PxDefaultCpuDispatcher.h>
#include <extensions/PxDefaultSimulationFilterShader.h>
#include <extensions/PxRigidBodyExt.h>

#include <foundation/PxFoundation.h>
#include <foundation/PxTransform.h>
#include <foundation/PxPhysicsVersion.h>

#include <geometry/PxBoxGeometry.h>
#include <common/PxTolerancesScale.h>
#include <pvd/PxPvdTransport.h>

#include <PxPhysics.h>
#include <PxSceneDesc.h>
#include <PxScene.h>
#include <pvd/PxPvd.h>

//Esto es para crear objetos en la escena y luego ver su comportamiento, a futuro no estara aqui
#include <PxRigidDynamic.h>
#include <PxRigidStatic.h>
#include <PxActor.h>

#include "RigidBody.h"

#include <filesystem>
#include <iostream>

#include <ctype.h>

#include <vector>

#include <iostream>


physx::PxDefaultAllocator gAllocator;
physx::PxDefaultErrorCallback gErrorCallback;


    

vdk_physics::PhysicsManager::PhysicsManager()
{
	gFoundation = nullptr;
	gPhysics = nullptr;
	gScene = nullptr;
	gDispatcher = nullptr;
}

void vdk_physics::PhysicsManager::initPhysics()
{
    PX_UNUSED(true);

	gFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, gAllocator, gErrorCallback);
	gPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *gFoundation, physx::PxTolerancesScale(),true);
	gDispatcher = physx::PxDefaultCpuDispatcherCreate(2);

	// For Solid Rigids +++++++++++++++++++++++++++++++++++++
    gMaterial = gPhysics->createMaterial(1, 1, 1);

	//solidoEstatico = new vdk_physics::RigidBody();
        createPhysicScene();

}


void vdk_physics::PhysicsManager ::updatePhyscis(bool interactive, double t)
{
    PX_UNUSED(interactive);

	gScene->simulate(t);
    gScene->fetchResults(true);
}

vdk_physics::PhysicsManager::~PhysicsManager()
{
    
}

void vdk_physics::PhysicsManager::cleanupPhysics(bool interactive)
{
    PX_UNUSED(interactive);
	// -----------------------------------------------------
	gScene->release();
	gDispatcher->release();
	// -----------------------------------------------------
	gPhysics->release();
	gFoundation->release();
}

VDK_API void vdk_physics::PhysicsManager::createPhysicScene(/*VdkVector*/)
{
    physx::PxSceneDesc sceneDesc(gPhysics->getTolerancesScale());
    sceneDesc.gravity = physx::PxVec3(0.f,9.8f,0.0f);
    sceneDesc.cpuDispatcher = gDispatcher;
    sceneDesc.filterShader = physx::PxDefaultSimulationFilterShader;
    // sceneDesc.simulationEventCallback = &gContactReportCallback;
    gScene = gPhysics->createScene(sceneDesc);
}

VDK_API void vdk_physics::PhysicsManager::freePhysicScene(int id)
{
    gScene->release();
}

VDK_API physx::PxRigidBody *vdk_physics::PhysicsManager::createRigidbody(const ShapeData &data)
{
    physx::PxRigidDynamic *rigDin = gPhysics->createRigidDynamic(physx::PxTransform());
    physx::PxShape *shape = createShape(data);
    rigDin->attachShape(*shape);
    //dejamos la responsabilidad de la memoria de la forma en el rigid body
    shape->release();
    return rigDin;
}

VDK_API physx::PxShape *vdk_physics::PhysicsManager::createShape(const ShapeData &data)
{
    physx::PxShape * shape= nullptr;
    //physx::PxGeometry &geom = physx::PxBoxGeometry();
    switch(data.type)
    {
        case ShapeType::BOX:
            //geom = physx::PxBoxGeometry(data.box.hx, data.box.hy, data.box.hz);
            shape = gPhysics->createShape(physx::PxBoxGeometry(data.box.hx,data.box.hy,data.box.hz), *gMaterial);
            break;
        case ShapeType::CAPSULE:
            shape = gPhysics->createShape(physx::PxCapsuleGeometry(data.capsule.radious,data.capsule.halfHeight), *gMaterial);
            break;
        case ShapeType::SPHERE:
            shape = gPhysics->createShape(physx::PxSphereGeometry(data.sphere.radious), *gMaterial);
            break;
        default:
            break;
    }
    return shape;
}


void vdk_physics::PhysicsManager::onContact(const physx::PxContactPairHeader &pairHeader,
                                            const physx::PxContactPair *pairs, physx::PxU32 nbPairs)
{

}

void vdk_physics::PhysicsManager::onTrigger(physx::PxTriggerPair *pairs, physx::PxU32 count)
{

}

//vdk_physics::RigidBody* vdk_physics::PhysicsManager::createRigidBodyDynamic(std::vector<float> pos, std::vector<float> geoB, float mass)
//{
//	vdk_physics::RigidBody* solidoDinamico = new vdk_physics::RigidBody();
//	solidoDinamico->createRigidBody(vdk_physics::BodyType::DYNAMIC, gScene, gPhysics, gMaterial, pos, geoB, mass);
//	return solidoDinamico;
//	//solidoDinamico = gPhysics->createRigidDynamic(physx::PxTransform(0, 0, 0));
//
//	////solidoDinamico->setLinearVelocity({ 0,0,0 });
//	////solidoDinamico->setAngularVelocity({ 0,0,0 });
//
//	//PxShape* shape = gPhysics->createShape(physx::PxBoxGeometry(10, 10, 10), *gMaterial);
//	//solidoDinamico->attachShape(*shape);
//	////static_cast<physx::PxRigidDynamic*>(solidoDinamico)->;
//	//physx::PxRigidBodyExt::updateMassAndInertia(*solidoDinamico, 0.15);
//	//solidoDinamico->setMass(10);
//	//gScene->addActor(*solidoDinamico);
//}
//
//vdk_physics::RigidBody* vdk_physics::PhysicsManager::createRigidBodyStatic(std::vector<float> pos, std::vector<float> geoB)
//{
//	vdk_physics::RigidBody* solidoEstatico = new vdk_physics::RigidBody();
//	solidoEstatico->createRigidBody(vdk_physics::BodyType::STATIC, gScene, gPhysics, gMaterial, { 0,-40,0 }, { 100,10,100 }, 0);
//	return solidoEstatico;
//	/*solidoEstatico = gPhysics->createRigidStatic(physx::PxTransform(0, -40, 0));
//	PxShape* shape2 = gPhysics->createShape(physx::PxBoxGeometry(10, 10, 10), *gMaterial);
//	solidoEstatico->attachShape(*shape2);
//	gScene->addActor(*solidoEstatico);*/
//}
