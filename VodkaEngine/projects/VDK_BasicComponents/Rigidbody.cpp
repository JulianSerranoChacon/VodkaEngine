#include "RigidBody.h"
#include <PxPhysicsAPI.h> //Se quitara despues, ahora es para ver si funciona
#include <iostream>
#include <ctype.h>
#include <vector>
#include <list>
#include "PxRigidActor.h"
#include "PxRigidDynamic.h"
#include "PxRigidStatic.h"

vdk_physics::RigidBody::RigidBody()
{
}

vdk_physics::RigidBody::~RigidBody()
{
}

void vdk_physics::RigidBody::awake()
{

}

void vdk_physics::RigidBody::start()
{
}

void vdk_physics::RigidBody::update()
{
}

void vdk_physics::RigidBody::lateUpdate()
{
}

void vdk_physics::RigidBody::fixedUpdate()
{
}

void vdk_physics::RigidBody::onEnable()
{
}

void vdk_physics::RigidBody::onDisable()
{
}

void vdk_physics::RigidBody::onDestroy()
{
}

void vdk_physics::RigidBody::setPxPhysics(physx::PxPhysics* px)
{
	Px = px;
}

void vdk_physics::RigidBody::addForce(float fX, float fY, float fZ)
{
	if (bodyType == BodyType::DYNAMIC || bodyType == BodyType::KINEMATIC)
		rigidBodyDynamic->addForce({ fX,fY,fZ }, physx::PxForceMode::eIMPULSE);
}

void vdk_physics::RigidBody::movePosition(float fX, float fY, float fZ)
{
	if (bodyType == BodyType::DYNAMIC || bodyType == BodyType::KINEMATIC)
		rigidBodyDynamic->setLinearVelocity({ fX,fY,fZ });
	else
		rigidBodyStatic->setGlobalPose({ fX,fY,fZ });
}

void vdk_physics::RigidBody::moveRotation(float fX, float fY, float fZ)
{
}
