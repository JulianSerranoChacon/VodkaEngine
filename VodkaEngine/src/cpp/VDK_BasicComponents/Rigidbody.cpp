#include "RigidBody.h"
#include <PxPhysicsAPI.h> //Se quitara despues, ahora es para ver si funciona
#include <iostream>
#include <ctype.h>
#include <vector>
#include <list>
#include "PxPhysics.h"
#include "PxScene.h"
#include "PxRigidActor.h"
#include <extensions/PxRigidBodyExt.h>
#include "VDK_Physics/PhysicsManager.h"
#include "VDK_EC/GameObject.h"
#include "Collider.h"

vdk_physics::RigidBody::RigidBody() : Component()
{
	_bodyType = vdk_physics::RigidBodyType::DYNAMIC;
	_mActor = nullptr;
}

vdk_physics::RigidBody::~RigidBody()
{
}

void vdk_physics::RigidBody::createRigidBody(RigidBodyType type, physx::PxScene* scene, physx::PxPhysics* physics, float mass)
{
	vdk_physics::PhysicsManager* phMan = vdk_physics::PhysicsManager::getInstance();

	if (_mActor) {
		scene->removeActor(*_mActor);
		_mActor->release();
	}

	//TODO assert
	getGameObject()->hasComponent<vdk_physics::Collider>();

	switch (type) {
	case RigidBodyType::DYNAMIC: {
		phMan->setDynamicBody(getGameObject()->getComponent<vdk_physics::Collider>()->_mActor);
		_mActor = getGameObject()->getComponent<vdk_physics::Collider>()->_mActor;

		static_cast<physx::PxRigidDynamic*>(_mActor)->setMass(mass);
		static_cast<physx::PxRigidDynamic*>(_mActor)->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, false);
		physx::PxRigidBodyExt::updateMassAndInertia(*static_cast<physx::PxRigidDynamic*>(_mActor), 0.15);
		break;
		}
	case RigidBodyType::STATIC: {
		phMan->setStaticBody(getGameObject()->getComponent<vdk_physics::Collider>()->_mActor);
		_mActor = getGameObject()->getComponent<vdk_physics::Collider>()->_mActor;
		break;
		}
	}

	scene->addActor(*_mActor);
}

void vdk_physics::RigidBody::addForce(float fX, float fY, float fZ)
{
    if(_bodyType == RigidBodyType::DYNAMIC)
    {
		static_cast<physx::PxRigidDynamic*>(_mActor)->addForce({ fX,fY,fZ }, physx::PxForceMode::eIMPULSE);
	}
}

void vdk_physics::RigidBody::setVelocity(float fX, float fY, float fZ)
{
	if (_bodyType == RigidBodyType::DYNAMIC)
		static_cast<physx::PxRigidDynamic*>(_mActor)->setLinearVelocity({ fX,fY,fZ });
	else
		static_cast<physx::PxRigidStatic*>(_mActor)->setGlobalPose({ fX,fY,fZ });
}

void vdk_physics::RigidBody::setAngularVelocity(float fX, float fY, float fZ)
{
	if (_bodyType == RigidBodyType::DYNAMIC)
		static_cast<physx::PxRigidDynamic*>(_mActor)->setAngularVelocity({ fX,fY,fZ });
}

void vdk_physics::RigidBody::setMass(float mass)
{
	if (_bodyType == RigidBodyType::DYNAMIC)
		static_cast<physx::PxRigidDynamic*>(_mActor)->setMass(mass);
}

void vdk_physics::RigidBody::setBodyType(RigidBodyType type)
{
	_bodyType = type;
}

physx::PxVec3 vdk_physics::RigidBody::getVelocity()
{
	return static_cast<physx::PxRigidDynamic*>(_mActor)->getLinearVelocity();
}

physx::PxVec3 vdk_physics::RigidBody::getAngularVelocity()
{
	return static_cast<physx::PxRigidDynamic*>(_mActor)->getAngularVelocity();
}

float vdk_physics::RigidBody::getMass()
{
	return static_cast<physx::PxRigidDynamic*>(_mActor)->getMass();
}

vdk_physics::RigidBodyType vdk_physics::RigidBody::getBodyType()
{
	return _bodyType;
}

physx::PxRigidActor* vdk_physics::RigidBody::getActor()
{
	return _mActor;
}
