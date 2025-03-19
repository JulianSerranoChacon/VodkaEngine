#include "Collider.h"
#include "VDK_Physics/PhysicsManager.h"

vdk_physics::Collider::Collider() : Component()
{
	mMaterial = nullptr;
	bodyForm = vdk_physics::ShapeType::BOX;
}

vdk_physics::Collider::~Collider()
{
}

void vdk_physics::Collider::createCollider(ShapeType form, physx::PxScene* scene, physx::PxPhysics* physics, physx::PxMaterial* material)
{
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
