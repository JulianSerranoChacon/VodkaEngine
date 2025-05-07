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

#include "vdk_Debug/DebugMain.h"
#include "RigidBody.h"
#include "VDK_EC/GameObject.h"
#include "VDK_Physics/PhysicsManager.h"
#include "Vektor.h"
#include "Transform.h"
#include "BasicComponentsDefs.h"
#include "VDK_Physics/PhysicDefs.h"
#include "VdkException.h"

vdk_physics::Collider::Collider() : Component()
{

}

vdk_physics::Collider::~Collider()
{
}

void vdk_physics::Collider::awake()
{
	if (_mActor == nullptr) {
		createCollider(_mShapeData, _mMaterialData,_trigger, _mLayer);
	}
	vdk_EC::GameObject* object = getGameObject();

	// actualizar transform
	vdk_EC::Transform* tr = object->getComponent<vdk_EC::Transform>();

	_mActor->setGlobalPose(physx::PxTransform(
		toPxVec(tr->getAbsolutePosition()),
		toPxQuat(tr->getAbsoluteRotation())
	));


}

void vdk_physics::Collider::createCollider(const vdk_physics::ShapeData& form,
                                           const vdk_physics::MaterialData& material,
                                           bool isTrigger, int collisionLayer)
{
	vdk_physics::PhysicsManager* phMan = vdk_physics::PhysicsManager::getInstance();
	
	_mActor = phMan->createStaticRigidbody(getGameObject()->getScene()->getName());

	vdk_EC::Transform* tr = getComponent<vdk_EC::Transform>();

    _mActor->userData = (void*)&getGameObject()->getUID();

	// creacion de la forma correspondiente
	physx::PxShape* shape = phMan->createShape(form, material, collisionLayer);

	if (shape != nullptr) {
		// establecemos si es un trigger o no
		shape->setFlag(physx::PxShapeFlag::eSIMULATION_SHAPE, !isTrigger);
		shape->setFlag(physx::PxShapeFlag::eTRIGGER_SHAPE, isTrigger);
		_mActor->attachShape(*shape);
	}
	else {
		throw vdk_Utils::VdkException("No se pudo crear una shape correcta, parametros invalidos");
	}

	// la responsabilidad se queda ligada al rigidbody
	shape->release();
}

void vdk_physics::Collider::initSerializedFields(
	std::unordered_map<std::string, vdk_EC::SerializedObject> const& map)
{
	
	try
	{
		vdk_debug::log("Inicializando Campos de Collider");


		ShapeData shapeData;

		shapeData.type = (ShapeType)getValue<int>(map, "colliderType");

		std::unordered_map<std::string, vdk_EC::SerializedObject> shape;

		switch (shapeData.type)
		{
		case ShapeType::BOX:
			shape = getValue<std::unordered_map<std::string, vdk_EC::SerializedObject>>(map, "boxCollider");
			shapeData.box.hx = getValue<float>(shape, "sizeX");
			shapeData.box.hy = getValue<float>(shape, "sizeY");
			shapeData.box.hz = getValue<float>(shape, "sizeZ");
			break;
		case ShapeType::SPHERE:
			shapeData.sphere.radious = getValue<float>(map, "sphereColliderRadius");
			break;
		case ShapeType::CAPSULE:
			shape = getValue< std::unordered_map<std::string, vdk_EC::SerializedObject>>(map, "capsuleCollider");
			shapeData.capsule.radious = getValue<float>(shape, "radius");
			shapeData.capsule.halfHeight = getValue<float>(shape, "halfHeight");
			break;
		default:
			break;
		}

		_mShapeData = shapeData;

		MaterialData material;
		auto materialData = getValue<std::unordered_map<std::string, vdk_EC::SerializedObject>>(map,"material");
		material.staticFriction = getValue<float>( materialData, "staticFriction" );
		material.dynamicFriction = getValue<float>( materialData, "dynamicFriction" );
		material.restitution = getValue<float>( materialData, "restitution" );

		_mMaterialData = material;

		int collisionLayer = getValue<int>(map, "collisionLayer");
		if (collisionLayer < 0 || collisionLayer > MAX_NUM_COLLISION_LAYERS)
		{
			vdk_debug::warning("Layer de colisiones fuera de rango (0-31), moviendo a la capa por defecto (0)");
			collisionLayer = 0; //En caso de error que sea la capa por defecto
		}
		_mLayer = collisionLayer;

		_trigger = getValue<bool>(map, "isTrigger");
	}
	catch (vdk_Utils::VdkException& e)
	{
		throw vdk_Utils::VdkException(("Error inicializando collider de la entidad ", getGameObject()->getUID(), e.what()));
	}
}

void vdk_physics::Collider::onSceneChange(const vdk_EC::Scene* newScene)
{
	if (getComponent<vdk_physics::RigidBody>() == nullptr) {

		auto manager = vdk_physics::PhysicsManager::getInstance();
		physx::PxRigidActor* newActor = manager->createStaticRigidbody(newScene->getName().value());
		
		physx::PxShape** shapes = (physx::PxShape**)malloc(sizeof(physx::PxShape*) * _mActor->getNbShapes());
		_mActor->getShapes(shapes, _mActor->getNbShapes());

		if (shapes != nullptr) {
			for (int i = 0; i < _mActor->getNbShapes(); i++)
			{
				newActor->attachShape(*shapes[i]);
			}
		}

		_mActor->getScene()->removeActor(*_mActor);
		_mActor->release();
		free(shapes);

		_mActor = newActor;
	}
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
		toPxQuat(tr->getAbsoluteRotation())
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


void vdk_physics::Collider::onDestroy()
{
	if (_mActor) {
		_mActor->userData = nullptr;
		_mActor->release();
		_mActor = nullptr;

		_mMaterial = nullptr;
	}
}

VDK_API void vdk_physics::Collider::onDisable()
{
	if (_mActor && _mActor->getScene()) {
		_mActor->getScene()->removeActor(*_mActor);
	}
}

VDK_API void vdk_physics::Collider::onEnable()
{
	if (_mActor) {
		vdk_physics::PhysicsManager::getInstance()->addActorToScene(
			getGameObject()->getScene()->getName(), *_mActor
		);
	}
}

int vdk_physics::Collider::getLayer()
{
	return (int)_mActor->userData;
}

