#include "Collider.h"
#include <PxPhysicsAPI.h> //Se quitara despues, ahora es para ver si funciona
#include <iostream>
#include <ctype.h>
#include <vector>
#include <list>
#include "PxPhysics.h"
#include "PxScene.h"
#include "PxMaterial.h"
#include "PxRigidActor.h"
#include <extensions/PxRigidBodyExt.h>
#include "VDK_Physics/PhysicsManager.h"

vdk_physics::Collider::Collider() : Component()
{
	mMaterial = nullptr;
	bodyForm = vdk_physics::ShapeType::BOX;
	mActor = nullptr;
}

vdk_physics::Collider::~Collider()
{
}

void vdk_physics::Collider::createCollider(ShapeType form, physx::PxScene* scene, physx::PxPhysics* physics, physx::PxMaterial* material, physx::PxRigidActor* actor)
{
	mActor = actor;
	mMaterial = material;
	bodyForm = form;

	if (shape) {
		mActor->detachShape(*shape);
		shape->release();
	}

	switch (bodyForm) {
	case ShapeType::BOX: {
		shape = physics->createShape(physx::PxBoxGeometry({ 10,10,10 }), *material);
		break;
	}
	case ShapeType::SPHERE: {
		shape = physics->createShape(physx::PxSphereGeometry(5), *material);
		break;
	}
	case ShapeType::CAPSULE: {
		shape = physics->createShape(physx::PxCapsuleGeometry(5, 5), *material);
		break;
	}
	}
	mActor->attachShape(*shape);
}

void vdk_physics::Collider::setMaterial(physx::PxMaterial* material)
{
	shape->setMaterials(&material, 1);
	mMaterial = material;
}

physx::PxShape* vdk_physics::Collider::getShape()
{
	return shape;
}
