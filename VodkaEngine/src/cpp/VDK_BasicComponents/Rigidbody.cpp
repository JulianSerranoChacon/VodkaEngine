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

vdk_physics::RigidBody::RigidBody() : Component()
{
	mScene = nullptr;
	mPx = nullptr;
	mMaterial = nullptr;
	bodyType = vdk_physics::BodyType::DYNAMIC;
	mass = 0;
	rigidBodyDynamic = nullptr;
	rigidBodyStatic = nullptr;
}

vdk_physics::RigidBody::~RigidBody()
{
}

void vdk_physics::RigidBody::createRigidBody(BodyType type, physx::PxScene* scene, physx::PxPhysics* physics, physx::PxMaterial* material, std::vector<float> pos, std::vector<float> geoB, float mass)
{

	mScene = scene;
	mPx = physics;
	mMaterial = material;
	bodyType = type;

	if (rigidBodyDynamic) {
		mScene->removeActor(*rigidBodyDynamic);
		rigidBodyDynamic->release();
	}

	if (rigidBodyStatic) {
		mScene->removeActor(*rigidBodyStatic);
		rigidBodyStatic->release();
	}

	switch (bodyType) {
	case BodyType::DYNAMIC: {
		rigidBodyDynamic = mPx->createRigidDynamic(physx::PxTransform(pos[0], pos[1], pos[2]));

		physx::PxShape* shape = mPx->createShape(physx::PxBoxGeometry(geoB[0], geoB[1], geoB[2]), *mMaterial);
		rigidBodyDynamic->attachShape(*shape);
		//static_cast<physx::PxRigidDynamic*>(solidoDinamico)->;
		physx::PxRigidBodyExt::updateMassAndInertia(*rigidBodyDynamic, 0.15);
		rigidBodyDynamic->setMass(mass);
		mScene->addActor(*rigidBodyDynamic);
		break;
	}
	case BodyType::KINEMATIC: {
		rigidBodyDynamic = mPx->createRigidDynamic(physx::PxTransform(pos[0], pos[1], pos[2]));

		physx::PxShape* shape = mPx->createShape(physx::PxBoxGeometry(geoB[0], geoB[1], geoB[2]), *mMaterial);
		rigidBodyDynamic->attachShape(*shape);
		//static_cast<physx::PxRigidDynamic*>(solidoDinamico)->;
		physx::PxRigidBodyExt::updateMassAndInertia(*rigidBodyDynamic, 0.15);
		rigidBodyDynamic->setMass(mass);
		mScene->addActor(*rigidBodyDynamic);
		break;
	}
	case BodyType::STATIC: {

		rigidBodyStatic = mPx->createRigidStatic(physx::PxTransform(pos[0], pos[1], pos[2]));
		physx::PxShape* shape = mPx->createShape(physx::PxBoxGeometry(geoB[0], geoB[1], geoB[2]), *mMaterial);
		rigidBodyStatic->attachShape(*shape);
		mScene->addActor(*rigidBodyStatic);
		break;
	}
	}
	return;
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
	mPx = px;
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

physx::PxRigidDynamic* vdk_physics::RigidBody::getDynamic()
{
	return rigidBodyDynamic;
}
