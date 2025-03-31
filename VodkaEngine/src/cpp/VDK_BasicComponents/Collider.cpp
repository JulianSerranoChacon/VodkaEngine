#include "Collider.h"

#include <ctype.h>
#include <list>
#include <vector>

#include <PxPhysicsAPI.h> //Se quitara despues, ahora es para ver si funciona
#include <extensions/PxRigidBodyExt.h>

#include <PxMaterial.h>
#include <PxPhysics.h>
#include <PxRigidActor.h>
#include <PxScene.h>

#include "DebugMain.h"
#include "RigidBody.h"
#include "VDK_EC/GameObject.h"
#include "VDK_Physics/PhysicsManager.h"
#include "Vektor.h"
#include "Transform.h"
#include "BasicComponentsDefs.h"

vdk_physics::Collider::Collider() : Component()
{
}

vdk_physics::Collider::~Collider()
{
}

void vdk_physics::Collider::awake()
{
	vdk_EC::GameObject* object = getGameObject();

	// actualizar transform
	vdk_EC::Transform* tr = object->getComponent<vdk_EC::Transform>();

	_mActor->setGlobalPose(physx::PxTransform(
		toPxVec(tr->getAbsolutePosition()),
		tr->getAbsoluteRotation().toPhysixQuat()
	));


}

void vdk_physics::Collider::createCollider(const vdk_physics::ShapeData& form,
	const vdk_physics::MaterialData& material,
	bool isTrigger)
{
	vdk_physics::PhysicsManager* phMan = vdk_physics::PhysicsManager::getInstance();

	// TODO permitir que los componentes sepan a que escena pertenecen
	_mActor = phMan->createStaticRigidbody(getGameObject()->getSceneUid());

	_mActor->userData = (void*)&getGameObject()->getUId();

	// creacion de la forma correspondiente
	physx::PxShape* shape = phMan->createShape(form, material);

	// establecemos si es un trigger o no
	shape->setFlag(physx::PxShapeFlag::eSIMULATION_SHAPE, !isTrigger);
	shape->setFlag(physx::PxShapeFlag::eTRIGGER_SHAPE, isTrigger);
	_mActor->attachShape(*shape);
	// la responsabilidad se queda ligada al rigidbody
	shape->release();
}

void vdk_physics::Collider::initSerializedFields(
	std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
	vdk_debug::log("Inicializando Campos de Collider");

	auto shape = map.at("shapeData").getMap().value();

	ShapeData shapeData;

	shapeData.type = (ShapeType)std::get<int>(shape.at("type").getBasicValue().value());

	switch (shapeData.type)
	{
	case ShapeType::BOX:
		shapeData.box.hx = std::get<float>(shape.at("hx").getBasicValue().value());
		shapeData.box.hy = std::get<float>(shape.at("hy").getBasicValue().value());
		shapeData.box.hz = std::get<float>(shape.at("hz").getBasicValue().value());
		break;
	case ShapeType::SPHERE:
		shapeData.sphere.radious = std::get<float>(shape.at("radious").getBasicValue().value());
		break;
	case ShapeType::CAPSULE:
		shapeData.capsule.radious = std::get<float>(shape.at("radious").getBasicValue().value());
		shapeData.capsule.halfHeight = std::get<float>(shape.at("halfHeight").getBasicValue().value());
		break;
	default:
		break;
	}

	MaterialData material;
	auto materialData = map.at("materialData").getMap().value();
	material.staticFriction =
		std::get<float>(materialData.at("staticFriction").getBasicValue().value());
	material.dynamicFriction =
		std::get<float>(materialData.at("dynamicFriction").getBasicValue().value());
	material.restitution = std::get<float>(materialData.at("restitution").getBasicValue().value());


	createCollider(shapeData, material, std::get<bool>(map.at("isTrigger").getBasicValue().value()));
}

void vdk_physics::Collider::setMaterial(physx::PxMaterial* material)
{
	physx::PxShape** shapes = (physx::PxShape**)malloc(sizeof(physx::PxShape*) * _mActor->getNbShapes());
	_mActor->getShapes(shapes, _mActor->getNbShapes());

	if (shapes != nullptr) {

		for (int i = 0; i < _mActor->getNbShapes(); i++)
		{
			shapes[i]->setMaterials(&material, 1);
		}
	}
	free(shapes);
}

void vdk_physics::Collider::scale(vdk_Utils::Vektor3 scale)
{
	physx::PxShape** shapes = (physx::PxShape**)malloc(sizeof(physx::PxShape*) * _mActor->getNbShapes());
	_mActor->getShapes(shapes, _mActor->getNbShapes());

	// TODO invertir la escala del transform
	vdk_Utils::Vektor3 scaleConversor = getGameObject()->getComponent<vdk_EC::Transform>()->getAbsoluteScale();
	
	scaleConversor.setX(1/scaleConversor.getX());
	scaleConversor.setY(1/scaleConversor.getY());
	scaleConversor.setZ(1/scaleConversor.getZ());

	if (shapes != nullptr) {
		for (int i = 0; i < _mActor->getNbShapes(); i++)
		{
			// escala 1
			vdk_physics::PhysicsManager::getInstance()->scaleShape(*shapes[i], scaleConversor);
			// nueva escala
			vdk_physics::PhysicsManager::getInstance()->scaleShape(*shapes[i], scale);
		}
	}

	free(shapes);
}

void vdk_physics::Collider::setTrigger(bool trigger)
{
	physx::PxShape* shapes;
	_mActor->getShapes(&shapes, _mActor->getNbShapes());

	for (int i = 0; i < _mActor->getNbShapes(); i++)
	{
		// establecemos si es un trigger o no
		shapes[i].setFlag(physx::PxShapeFlag::eSIMULATION_SHAPE, !trigger);
		shapes[i].setFlag(physx::PxShapeFlag::eTRIGGER_SHAPE, trigger);
	}
	_trigger = trigger;
}

void vdk_physics::Collider::updatePhysicTransform()
{

	vdk_EC::Transform* tr = getGameObject()->getComponent<vdk_EC::Transform>();

	_mActor->setGlobalPose(physx::PxTransform(
		toPxVec(tr->getAbsolutePosition()),
		tr->getAbsoluteRotation().toPhysixQuat()
	));
}

void vdk_physics::Collider::updateTrasform()
{

	physx::PxTransform pxTr = _mActor->getGlobalPose();

	vdk_EC::Transform* tr = getGameObject()->getComponent<vdk_EC::Transform>();

	tr->setAbsolutePosition(toVektor(pxTr.p));
	vdk_Utils::Katernion qu = toKaternion(pxTr.q);
	tr->setAbsoluteRotation(qu);
}

void vdk_physics::Collider::manageCollision(const vdk_physics::CollisionData& coll)
{

	vdk_EC::GameObject* const A = getGameObject();
	vdk_EC::GameObject* const B = getGameObject()->findObjectByUid(coll.otherUid);

	Collision c;
	c.other = B;
	c.transform = B->getComponent<vdk_EC::Transform>();
	c.rigidBody = B->getComponent<vdk_physics::RigidBody>();
	c.angularVelocity = coll.angularVelocity;
	c.linearVelocity = coll.linearVelocity;

	// TODO obtener la lista de los componentes para informar del enter o exit pertinente
	switch (coll.type)
	{
	case vdk_physics::CollisonType::COLLISON_ENTER:

		break;
	case vdk_physics::CollisonType::COLLISON_EXIT:

		break;
	case vdk_physics::CollisonType::TRIGGER_ENTER:

		break;
	case vdk_physics::CollisonType::TRIGGER_EXIT:

		break;
	default:
		break;
	}
}