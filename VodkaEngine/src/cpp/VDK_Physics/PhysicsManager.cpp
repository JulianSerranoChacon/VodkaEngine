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


using namespace physx;
PxDefaultAllocator gAllocator;
PxDefaultErrorCallback gErrorCallback;

vdk_physics::RigidBody* solidoDinamico;
vdk_physics::RigidBody* solidoEstatico;
    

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


	solidoDinamico = new vdk_physics::RigidBody();
	solidoDinamico->createRigidBody(vdk_physics::BodyType::DYNAMIC, gScene, gPhysics, gMaterial, { 0,0,0 }, { 10,10,10 }, 10);
	//solidoEstatico = new vdk_physics::RigidBody();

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
	//std::cout << solidoDinamico->getGlobalPose().p.y << std::endl;
	//std::cout << solidoDinamico->getDynamic()->getGlobalPose().p.y << std::endl;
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
