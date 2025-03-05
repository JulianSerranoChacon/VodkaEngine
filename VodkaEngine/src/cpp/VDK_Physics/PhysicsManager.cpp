#include "PhysicsManager.h"
//#include <PxPhysicsAPI.h>

#include <filesystem>
#include <iostream>

#include <ctype.h>

#include <vector>

#include <iostream>


using namespace physx;
PxDefaultAllocator gAllocator;
PxDefaultErrorCallback gErrorCallback;

    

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

	gFoundation = PxCreateFoundation(PX_FOUNDATION_VERSION, gAllocator, gErrorCallback);

	gPvd = PxCreatePvd(*gFoundation);
	PxPvdTransport* transport = PxDefaultPvdSocketTransportCreate(PVD_HOST, 5425, 10);
	gPvd->connect(*transport,PxPvdInstrumentationFlag::eALL);

	gPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *gFoundation, PxTolerancesScale(),true,gPvd);

	gMaterial = gPhysics->createMaterial(0.5f, 0.5f, 0.6f);

	// For Solid Rigids +++++++++++++++++++++++++++++++++++++
	PxSceneDesc sceneDesc(gPhysics->getTolerancesScale());
	sceneDesc.gravity = PxVec3(0.0f, -9.8f, 0.0f);
	gDispatcher = PxDefaultCpuDispatcherCreate(2);
	sceneDesc.cpuDispatcher = gDispatcher;
	//sceneDesc.filterShader = contactReportFilterShader;
	//sceneDesc.simulationEventCallback = &gContactReportCallback;
	gScene = gPhysics->createScene(sceneDesc);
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
	PxPvdTransport* transport = gPvd->getTransport();
	gPvd->release();
	transport->release();
	
	gFoundation->release();
}