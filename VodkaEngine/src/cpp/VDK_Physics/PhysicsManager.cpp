#include "PhysicsManager.h"
//#include <PxPhysicsAPI.h>

#include <filesystem>
#include <iostream>

#include <ctype.h>

#include <extensions/PxDefaultAllocator.h>
#include <extensions/PxDefaultErrorCallback.h>
#include <extensions/PxDefaultCpuDispatcher.h>
//#include <extensions/ContactReportCallback.h>

#include <foundation/PxFoundation.h>
#include <foundation/PxTransform.h>
#include <foundation/PxFoundationConfig.h>
#include <foundation/PxPhysicsVersion.h>

#include <common/PxTolerancesScale.h>
#include <pvd/PxPvdTransport.h>

#include <PxPhysics.h>
#include <PxSceneDesc.h>
#include <PxScene.h>



#include <vector>

#include <iostream>


using namespace physx;

PxDefaultAllocator		gAllocator;
PxDefaultErrorCallback	gErrorCallback;
PxDefaultCpuDispatcher*	gDispatcher = NULL;

PxFoundation*			gFoundation = NULL;
PxPhysics*				gPhysics	= NULL;


PxMaterial*				gMaterial	= NULL;

PxPvd*                  gPvd        = NULL;

PxScene*				gScene      = NULL;
//ContactReportCallback gContactReportCallback;

PxTransform* x, *y, *z, *origin;
PxSphereGeometry* gSphere = new PxSphereGeometry(10);




namespace vdk_render{
    

    VDK_API void PhysicsManager::initPhysics()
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


    VDK_API void PhysicsManager ::updatePhyscis(bool interactive, double t)
    {
        PX_UNUSED(interactive);
    	gScene->simulate(t);
	    gScene->fetchResults(true);
    }

    VDK_API PhysicsManager::~PhysicsManager()
    {
        
    }

    VDK_API void PhysicsManager::cleanupPhysics(bool interactive)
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
}