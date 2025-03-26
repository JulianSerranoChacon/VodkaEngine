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
	bodyType = vdk_physics::RigidBodyType::DYNAMIC;
	mActor = nullptr;
	/*rigidBodyDynamic = nullptr;
	rigidBodyStatic = nullptr;*/
}

vdk_physics::RigidBody::~RigidBody()
{
}

void vdk_physics::RigidBody::createRigidBody(RigidBodyType type, physx::PxScene* scene, physx::PxPhysics* physics, physx::PxMaterial* material, std::vector<float> pos, std::vector<float> geoB, float mass)
{

	/*if (rigidBodyDynamic) {
		scene->removeActor(*rigidBodyDynamic);
		rigidBodyDynamic->release();
	}

	if (rigidBodyStatic) {
		scene->removeActor(*rigidBodyStatic);
		rigidBodyStatic->release();
	}*/
	if (mActor) {
		scene->removeActor(*mActor);
		mActor->release();
	}

	switch (type) {
	case RigidBodyType::DYNAMIC: {
		/*rigidBodyDynamic = physics->createRigidDynamic(physx::PxTransform(pos[0], pos[1], pos[2]));

		physx::PxShape* shape = physics->createShape(physx::PxBoxGeometry(geoB[0], geoB[1], geoB[2]), *material);
		rigidBodyDynamic->attachShape(*shape);
		physx::PxRigidBodyExt::updateMassAndInertia(*rigidBodyDynamic, 0.15);
		rigidBodyDynamic->setMass(mass);
		rigidBodyDynamic->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, false);
		scene->addActor(*rigidBodyDynamic);*/

		mActor = physics->createRigidDynamic(physx::PxTransform(pos[0], pos[1], pos[2]));
		physx::PxShape* shape = physics->createShape(physx::PxBoxGeometry(geoB[0], geoB[1], geoB[2]), *material);
		mActor->attachShape(*shape);
		physx::PxRigidBodyExt::updateMassAndInertia(*static_cast<physx::PxRigidDynamic*>(mActor), 0.15);
		static_cast<physx::PxRigidDynamic*>(mActor)->setMass(mass);
		static_cast<physx::PxRigidDynamic*>(mActor)->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, false);
		//static_cast<physx::PxRigidDynamic*>(solidoDinamico)->;
		break;
		}
	case RigidBodyType::KINEMATIC: {
		//rigidBodyDynamic = physics->createRigidDynamic(physx::PxTransform(pos[0], pos[1], pos[2]));

		//physx::PxShape* shape = physics->createShape(physx::PxBoxGeometry(geoB[0], geoB[1], geoB[2]), *material);
		//rigidBodyDynamic->attachShape(*shape);
		//physx::PxRigidBodyExt::updateMassAndInertia(*rigidBodyDynamic, 0.15);
		//rigidBodyDynamic->setMass(mass);
		//rigidBodyDynamic->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, true);
		//scene->addActor(*rigidBodyDynamic);

		mActor = physics->createRigidDynamic(physx::PxTransform(pos[0], pos[1], pos[2]));
		physx::PxShape* shape = physics->createShape(physx::PxBoxGeometry(geoB[0], geoB[1], geoB[2]), *material);
		mActor->attachShape(*shape);
		physx::PxRigidBodyExt::updateMassAndInertia(*static_cast<physx::PxRigidDynamic*>(mActor), 0.15);
		static_cast<physx::PxRigidDynamic*>(mActor)->setMass(mass);
		static_cast<physx::PxRigidDynamic*>(mActor)->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, true);
		break;
		}
	case RigidBodyType::STATIC: {
		/*rigidBodyStatic = physics->createRigidStatic(physx::PxTransform(pos[0], pos[1], pos[2]));
		physx::PxShape* shape = physics->createShape(physx::PxBoxGeometry(geoB[0], geoB[1], geoB[2]), *material);
		rigidBodyStatic->attachShape(*shape);
		scene->addActor(*rigidBodyStatic);*/

		mActor = physics->createRigidStatic(physx::PxTransform(pos[0], pos[1], pos[2]));
		physx::PxShape* shape = physics->createShape(physx::PxBoxGeometry(geoB[0], geoB[1], geoB[2]), *material);
		mActor->attachShape(*shape);
		break;
		}
	}

	scene->addActor(*mActor);
}

void vdk_physics::RigidBody::addForce(float fX, float fY, float fZ)
{
    if(bodyType == RigidBodyType::DYNAMIC || bodyType == RigidBodyType::KINEMATIC)
    {
		static_cast<physx::PxRigidDynamic*>(mActor)->addForce({ fX,fY,fZ }, physx::PxForceMode::eIMPULSE);
	}
}

void vdk_physics::RigidBody::setVelocity(float fX, float fY, float fZ)
{
	if (bodyType == RigidBodyType::DYNAMIC || bodyType == RigidBodyType::KINEMATIC)
		static_cast<physx::PxRigidDynamic*>(mActor)->setLinearVelocity({ fX,fY,fZ });
	else
		static_cast<physx::PxRigidStatic*>(mActor)->setGlobalPose({ fX,fY,fZ });
}

void vdk_physics::RigidBody::setAngularVelocity(float fX, float fY, float fZ)
{
	if (bodyType == RigidBodyType::DYNAMIC || bodyType == RigidBodyType::KINEMATIC)
		static_cast<physx::PxRigidDynamic*>(mActor)->setAngularVelocity({ fX,fY,fZ });
}

void vdk_physics::RigidBody::setMass(float mass)
{
	if (bodyType == RigidBodyType::DYNAMIC || bodyType == RigidBodyType::KINEMATIC)
		static_cast<physx::PxRigidDynamic*>(mActor)->setMass(mass);
}

void vdk_physics::RigidBody::setMaterial(physx::PxMaterial* material)
{
	mMaterial = material;
}

void vdk_physics::RigidBody::setBodyType(RigidBodyType type)
{
	bodyType = type;
}

physx::PxVec3 vdk_physics::RigidBody::getVelocity()
{
	return static_cast<physx::PxRigidDynamic*>(mActor)->getLinearVelocity();
}

physx::PxVec3 vdk_physics::RigidBody::getAngularVelocity()
{
	return static_cast<physx::PxRigidDynamic*>(mActor)->getAngularVelocity();
}

float vdk_physics::RigidBody::getMass()
{
	return static_cast<physx::PxRigidDynamic*>(mActor)->getMass();
}

vdk_physics::RigidBodyType vdk_physics::RigidBody::getBodyType()
{
	return bodyType;
}

physx::PxRigidActor* vdk_physics::RigidBody::getActor()
{
	return mActor;
}
