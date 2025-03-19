#include "RigidBody.h"
#include <PxPhysicsAPI.h> //Se quitara despues, ahora es para ver si funciona
#include <iostream>
#include <ctype.h>
#include <vector>
#include <list>
#include "PxPhysics.h"
#include "PxScene.h"
#include "PxMaterial.h"
#include "PxRigidActor.h"
#include "PxRigidDynamic.h"
#include "PxRigidStatic.h"
#include <extensions/PxRigidBodyExt.h>
#include "VDK_Physics/PhysicsManager.h"

vdk_physics::RigidBody::RigidBody() : Component()
{
	mMaterial = nullptr;
	bodyType = vdk_physics::BodyType::DYNAMIC;
	rigidBodyDynamic = nullptr;
	rigidBodyStatic = nullptr;
}

vdk_physics::RigidBody::~RigidBody()
{
}

void vdk_physics::RigidBody::createRigidBody(BodyType type, physx::PxScene* scene, physx::PxPhysics* physics, physx::PxMaterial* material, std::vector<float> pos, std::vector<float> geoB, float mass)
{

	if (rigidBodyDynamic) {
		scene->removeActor(*rigidBodyDynamic);
		rigidBodyDynamic->release();
	}

	if (rigidBodyStatic) {
		scene->removeActor(*rigidBodyStatic);
		rigidBodyStatic->release();
	}

	switch (type) {
	case BodyType::DYNAMIC: {
		rigidBodyDynamic = physics->createRigidDynamic(physx::PxTransform(pos[0], pos[1], pos[2]));

		physx::PxShape* shape = physics->createShape(physx::PxBoxGeometry(geoB[0], geoB[1], geoB[2]), *material);
		rigidBodyDynamic->attachShape(*shape);
		//static_cast<physx::PxRigidDynamic*>(solidoDinamico)->;
		physx::PxRigidBodyExt::updateMassAndInertia(*rigidBodyDynamic, 0.15);
		rigidBodyDynamic->setMass(mass);
		rigidBodyDynamic->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, false);
		scene->addActor(*rigidBodyDynamic);
		break;
		}
	case BodyType::KINEMATIC: {
		rigidBodyDynamic = physics->createRigidDynamic(physx::PxTransform(pos[0], pos[1], pos[2]));

		physx::PxShape* shape = physics->createShape(physx::PxBoxGeometry(geoB[0], geoB[1], geoB[2]), *material);
		rigidBodyDynamic->attachShape(*shape);
		//static_cast<physx::PxRigidDynamic*>(solidoDinamico)->;
		physx::PxRigidBodyExt::updateMassAndInertia(*rigidBodyDynamic, 0.15);
		rigidBodyDynamic->setMass(mass);
		rigidBodyDynamic->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, true);
		scene->addActor(*rigidBodyDynamic);
		break;
		}
	case BodyType::STATIC: {

		rigidBodyStatic = physics->createRigidStatic(physx::PxTransform(pos[0], pos[1], pos[2]));
		physx::PxShape* shape = physics->createShape(physx::PxBoxGeometry(geoB[0], geoB[1], geoB[2]), *material);
		rigidBodyStatic->attachShape(*shape);
		scene->addActor(*rigidBodyStatic);
		break;
		}
	}
}

void vdk_physics::RigidBody::addForce(float fX, float fY, float fZ)
{
	if (bodyType == BodyType::DYNAMIC || bodyType == BodyType::KINEMATIC)
		rigidBodyDynamic->addForce({ fX,fY,fZ }, physx::PxForceMode::eIMPULSE);
}

void vdk_physics::RigidBody::setVelocity(float fX, float fY, float fZ)
{
	if (bodyType == BodyType::DYNAMIC || bodyType == BodyType::KINEMATIC)
		rigidBodyDynamic->setLinearVelocity({ fX,fY,fZ });
	else
		rigidBodyStatic->setGlobalPose({ fX,fY,fZ });
}

void vdk_physics::RigidBody::setAngularVelocity(float fX, float fY, float fZ)
{
	if (bodyType == BodyType::DYNAMIC || bodyType == BodyType::KINEMATIC)
		rigidBodyDynamic->setAngularVelocity({ fX,fY,fZ });
}

void vdk_physics::RigidBody::setMass(float mass)
{
	if (bodyType == BodyType::DYNAMIC || bodyType == BodyType::KINEMATIC)
		rigidBodyDynamic->setMass(mass);
}

void vdk_physics::RigidBody::setMaterial(physx::PxMaterial* material)
{
	mMaterial = material;
}

void vdk_physics::RigidBody::setBodyType(BodyType type)
{
	bodyType = type;
}

physx::PxVec3 vdk_physics::RigidBody::getVelocity()
{
	return rigidBodyDynamic->getLinearVelocity();
}

physx::PxVec3 vdk_physics::RigidBody::getAngularVelocity()
{
	return rigidBodyDynamic->getAngularVelocity();
}

float vdk_physics::RigidBody::getMass()
{
	return rigidBodyDynamic->getMass();
}

vdk_physics::BodyType vdk_physics::RigidBody::getBodyType()
{
	return bodyType;
}

physx::PxRigidDynamic* vdk_physics::RigidBody::getDynamic()
{
	return rigidBodyDynamic;
}
