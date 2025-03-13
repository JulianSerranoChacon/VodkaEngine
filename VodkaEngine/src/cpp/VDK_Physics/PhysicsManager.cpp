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

//Esto es para crear objetos en la escena y luego ver su comportamiento, a futuro no estara aqui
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

PxRigidActor* solidoDinamico;
    

vdk_physics::PhysicsManager::PhysicsManager()
{
	gFoundation = nullptr;
	gPhysics = nullptr;
	gMaterial = nullptr;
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
	
	static_cast<physx::PxRigidDynamic*>(solidoDinamico)->setLinearVelocity({ 1,0,0 });
	static_cast<physx::PxRigidDynamic*>(solidoDinamico)->setAngularVelocity({ 0,-3,0 });
	/*solidoDinamico->setLinearVelocity({ 0,0,0 });
	solidoDinamico->setAngularVelocity({ 0,-3,0 });*/
	/*PxShape* shape2 = CreateShape(PxBoxGeometry(10, 10, 10));
	solidoDinamico->attachShape(*shape2);*/

	//static_cast<physx::PxRigidDynamic*>(solidoDinamico)->;
	physx::PxRigidBodyExt::updateMassAndInertia(*static_cast<physx::PxRigidDynamic*>(solidoDinamico), 0.15);
	static_cast<physx::PxRigidDynamic*>(solidoDinamico)->setMass(10);
	//solidoDinamico->setMass(10);
	//solidoDinamico->setLinearVelocity(PxVec3(1.0f,0,0));
	gScene->addActor(*solidoDinamico);

}


void vdk_physics::PhysicsManager ::updatePhyscis(bool interactive, double t)
{
    PX_UNUSED(interactive);
	gScene->simulate(t);
    gScene->fetchResults(true);

	//PxVec3 velActual = solidoDinamico->getLinearVelocity();
	//solidoDinamico->setLinearVelocity(PxVec3(1.0f, velActual.y, velActual.z));
	//Solo son pruebas, luego se borra ok no nos maten
	//solidoDinamico->addForce(physx::PxVec3(1000, 1000, 1000), physx::PxForceMode::eFORCE);
	std::cout << static_cast<physx::PxRigidDynamic*>(solidoDinamico)->getLinearVelocity().x << std::endl;

	//std::cout << "Me estoy physiqueando" << std::endl;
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