#include "PhysicsManager.h"

#include <extensions/PxDefaultAllocator.h>
#include <extensions/PxDefaultErrorCallback.h>
#include <extensions/PxDefaultCpuDispatcher.h>
#include <extensions/PxDefaultSimulationFilterShader.h>
#include <extensions/PxRigidBodyExt.h>

#include <foundation/PxFoundation.h>
#include <foundation/PxTransform.h>
#include <foundation/PxPhysicsVersion.h>

#include <common/PxTolerancesScale.h>
#include <pvd/PxPvdTransport.h>

#include <PxPhysics.h>
#include <PxSceneDesc.h>
#include <PxScene.h>
#include <pvd/PxPvd.h>

#include <PxRigidDynamic.h>
#include <PxActor.h>

#include <filesystem>
#include <iostream>

#include <ctype.h>

#include <vector>

#include <iostream>


using namespace physx;
PxDefaultAllocator gAllocator;
PxDefaultErrorCallback gErrorCallback;

PxRigidDynamic* solidoDinamico;
    

vdk_physics::PhysicsManager::PhysicsManager()
{
	gFoundation = nullptr;
	gPhysics = nullptr;
	gMaterial = nullptr;
	gPvd = nullptr;
	gScene = nullptr;
	gDispatcher = nullptr;
}

void vdk_physics::PhysicsManager::initPhysics()
{
    PX_UNUSED(true);

	gFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, gAllocator, gErrorCallback);

	gPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *gFoundation, PxTolerancesScale(),true);

	gMaterial = gPhysics->createMaterial(0.5f, 0.5f, 0.6f);

	// For Solid Rigids +++++++++++++++++++++++++++++++++++++
	PxSceneDesc sceneDesc(gPhysics->getTolerancesScale());
	sceneDesc.gravity = PxVec3(0.0f, -9.8f, 0.0f);
	gDispatcher = PxDefaultCpuDispatcherCreate(2);
	sceneDesc.cpuDispatcher = gDispatcher;
	sceneDesc.filterShader = PxDefaultSimulationFilterShader;
	//sceneDesc.simulationEventCallback = &gContactReportCallback;
	gScene = gPhysics->createScene(sceneDesc);

	solidoDinamico = gPhysics->createRigidDynamic(physx::PxTransform(0, 0, 0));
	solidoDinamico->setLinearVelocity({ 0,0,0 });
	solidoDinamico->setAngularVelocity({ 0,3,0 });
	/*PxShape* shape2 = CreateShape(PxBoxGeometry(10, 10, 10));
	solidoDinamico->attachShape(*shape2);*/

	physx::PxRigidBodyExt::updateMassAndInertia(*solidoDinamico, 0.15);
	gScene->addActor(*solidoDinamico);

}


void vdk_physics::PhysicsManager ::updatePhyscis(bool interactive, double t)
{
    PX_UNUSED(interactive);
	gScene->simulate(t);
    gScene->fetchResults(true);
	std::cout << solidoDinamico->getGlobalPose().p.y << std::endl;
	//std::cout << "Me estoy physiqueando" << std::endl; //Solo son pruebas, luego se borra ok no nos maten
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
	PxPvdTransport* transport = gPvd->getTransport();
	gPvd->release();
	transport->release();
	
	gFoundation->release();
}