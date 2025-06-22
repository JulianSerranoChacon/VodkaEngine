#include "RigidBody.h"
#include <cassert>

#include <PxRigidActor.h>
#include <extensions/PxRigidBodyExt.h>
#include <PxRigidDynamic.h>
#include <PxScene.h>

#include "VDK_Physics/PhysicsManager.h"
#include "Collider.h"
#include "VDK_Debug/DebugMain.h"
#include "VDK_Utils/VdkException.h"

vdk_physics::RigidBody::RigidBody() : Component()
{
	_bodyType = vdk_physics::RigidBodyType::DYNAMIC;
	_mActor = nullptr;
	mass = 0.0f;
	damping = 0.0f;
	useDamping = false;
	CCDEnabled = false;
}

vdk_physics::RigidBody::~RigidBody()
{
}

void vdk_physics::RigidBody::awake()
{
	try {
		createRigidBody(_bodyType, mass, useDamping, damping, CCDEnabled);
	}
	catch (...) {
		throw;
	}
}

void vdk_physics::RigidBody::start()
{
}

void vdk_physics::RigidBody::update()
{
}

void vdk_physics::RigidBody::onSceneChange(const vdk_EC::Scene* newScene)
{
		auto manager = vdk_physics::PhysicsManager::getInstance();

		physx::PxRigidActor* newActor;
		switch (_bodyType)
		{
		case vdk_physics::RigidBodyType::DYNAMIC:
			newActor = manager->createDinamicRigidbody(newScene->getName().value());
			break;
		case vdk_physics::RigidBodyType::STATIC:
			newActor = manager->createStaticRigidbody(newScene->getName().value());
			break;
		default:
			newActor = manager->createStaticRigidbody(newScene->getName().value());
			break;
		}

		physx::PxShape** shapes = (physx::PxShape**)malloc(sizeof(physx::PxShape*) * _mActor->getNbShapes());
		_mActor->getShapes(shapes, _mActor->getNbShapes());

		if (shapes != nullptr) {
			for (unsigned int i = 0; i < _mActor->getNbShapes(); i++)
			{
				newActor->attachShape(*shapes[i]);
			}
		}

		_mActor->getScene()->removeActor(*_mActor);
		_mActor->release();
		free(shapes);

		_mActor = newActor;
		getComponent<Collider>()->_mActor = _mActor;
}

void vdk_physics::RigidBody::createRigidBody(RigidBodyType type, float mass, bool useDamping, float dampingD, bool CCDEnabled)
{
	vdk_physics::PhysicsManager* phMan = vdk_physics::PhysicsManager::getInstance();

	//TODO assert
	assert( getGameObject()->hasComponent<vdk_physics::Collider>() && "Un RigidBody debe tener un Collider para funcionar" );
	
	if (!getGameObject()->hasComponent<vdk_physics::Collider>()) {
		throw vdk_Utils::VdkException("Un RigidBody debe tener un Collider para funcionar");
	}



	vdk_physics::Collider* coll = getComponent<vdk_physics::Collider>();

	if (coll->_mActor == nullptr) {
		coll->createCollider(coll->_mShapeData,coll->_mMaterialData,coll->isTrigger(),coll->_mLayer);
	}

	switch (type) {
	case RigidBodyType::DYNAMIC: {
		phMan->setDynamicBody( coll->_mActor );
		_mActor = coll->_mActor;
		setMass(mass);
		physx::PxRigidBodyExt::updateMassAndInertia( *static_cast<physx::PxRigidDynamic*>(_mActor), (physx::PxReal)0.15 );

		if (CCDEnabled)
			static_cast<physx::PxRigidDynamic*>(_mActor)->setRigidBodyFlag(physx::PxRigidBodyFlag::eENABLE_CCD, true);

		if (useDamping)
			static_cast<physx::PxRigidDynamic*>(_mActor)->setLinearDamping(dampingD);
		//setVelocity({ 1,0,0 });
		//addForce({ 100,0,0 });
		/*freezeMovement(true, vdk_physics::PhysicAxes::X);
		freezeMovement(false, vdk_physics::PhysicAxes::X);*/
		
		//freezeRotation(true, vdk_physics::PhysicAxes::Z);
		//freezeRotation(false, vdk_physics::PhysicAxes::Z);
		break;
	}
	case RigidBodyType::STATIC: {
		phMan->setStaticBody( coll->_mActor );
		_mActor = coll->_mActor;
		break;
	}
	}
}

void vdk_physics::RigidBody::initSerializedFields(
	std::unordered_map<std::string, vdk_EC::SerializedObject> const& map )
{
	try
	{
		vdk_debug::log(vdk_debug::getLoc(), "Inicializando Campos de RigidBody");

		mass = getValue<float>(map, "mass");

		int type = getValue<int>(map, "rigidbodyType");

		useDamping = getValue<bool>(map, "useDamping");

		damping = getValue<float>(map, "damping");

		_bodyType = (RigidBodyType)type;

		CCDEnabled = getValue<bool>(map, "ccdEnabled");
	}
	catch (vdk_Utils::VdkException& e)
	{
		throw vdk_Utils::VdkException(("Error inicializando rigidBody de la entidad ", getGameObject()->getUID(), e.what()));
	}
}


void vdk_physics::RigidBody::addForce(vdk_Utils::Vektor3 force, vdk_physics::ForceType type )
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
	{
		static_cast<physx::PxRigidDynamic*>(_mActor)->addForce( {force.getX(), force.getY(), force.getZ()}, static_cast<physx::PxForceMode::Enum>(type));
	}
}

void  vdk_physics::RigidBody::addTorque(vdk_Utils::Vektor3 torque, vdk_physics::ForceType type )
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
	{
		static_cast<physx::PxRigidDynamic*>(_mActor)->addTorque({ torque.getX(), torque.getY(), torque.getZ() }, static_cast<physx::PxForceMode::Enum>(type) );
	}
}

void vdk_physics::RigidBody::setVelocity(vdk_Utils::Vektor3 velocity)
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
		static_cast<physx::PxRigidDynamic*>(_mActor)->setLinearVelocity( { velocity.getX(), velocity.getY(), velocity.getZ() } );
}

void vdk_physics::RigidBody::setAngularVelocity(vdk_Utils::Vektor3 angVel)
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
		static_cast<physx::PxRigidDynamic*>(_mActor)->setAngularVelocity( { angVel.getX(), angVel.getY(), angVel.getZ() } );
}

void vdk_physics::RigidBody::setMass( float mass )
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
		static_cast<physx::PxRigidDynamic*>(_mActor)->setMass( mass );
}

void vdk_physics::RigidBody::setBodyType( RigidBodyType type )
{
	_bodyType = type;
}


void vdk_physics::RigidBody::freezeRotation(bool freeze, vdk_physics::PhysicAxes axes) {

	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC) {

		physx::PxRigidDynamicLockFlag::Enum flag;

		switch (axes) {
		case vdk_physics::PhysicAxes::X: {
			flag = physx::PxRigidDynamicLockFlag::eLOCK_ANGULAR_X;
			break;
		}
		case vdk_physics::PhysicAxes::Y: {
			flag = physx::PxRigidDynamicLockFlag::eLOCK_ANGULAR_Y;
			break;
		}
		case vdk_physics::PhysicAxes::Z: {
			flag = physx::PxRigidDynamicLockFlag::eLOCK_ANGULAR_Z;
			break;
		}
		}

		physx::PxRigidDynamicLockFlags flags = static_cast<physx::PxRigidDynamic*>(_mActor)->getRigidDynamicLockFlags();

		if (freeze)
			flags |= physx::PxRigidDynamicLockFlags(flag);
		else
			flags &= ~physx::PxRigidDynamicLockFlags(flag);

		static_cast<physx::PxRigidDynamic*>(_mActor)->setRigidDynamicLockFlags(flags);
	}
}

void vdk_physics::RigidBody::freezeMovement(bool freeze, vdk_physics::PhysicAxes axes) {

	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC) {

		physx::PxRigidDynamicLockFlag::Enum flag;

		switch (axes) {
		case vdk_physics::PhysicAxes::X: {
			flag = physx::PxRigidDynamicLockFlag::eLOCK_LINEAR_X;
			break;
		}
		case vdk_physics::PhysicAxes::Y: {
			flag = physx::PxRigidDynamicLockFlag::eLOCK_LINEAR_Y;
			break;
		}
		case vdk_physics::PhysicAxes::Z: {
			flag = physx::PxRigidDynamicLockFlag::eLOCK_LINEAR_Z;
			break;
		}
		}

		physx::PxRigidDynamicLockFlags flags = static_cast<physx::PxRigidDynamic*>(_mActor)->getRigidDynamicLockFlags();

		if (freeze)
			flags |= physx::PxRigidDynamicLockFlags(flag);
		else
			flags &= ~physx::PxRigidDynamicLockFlags(flag);

		static_cast<physx::PxRigidDynamic*>(_mActor)->setRigidDynamicLockFlags(flags);
	}
}

vdk_Utils::Vektor3 vdk_physics::RigidBody::getVelocity()
{
	return vdk_physics::toVektor(static_cast<physx::PxRigidDynamic*>(_mActor)->getLinearVelocity());
}

vdk_Utils::Vektor3 vdk_physics::RigidBody::getAngularVelocity()
{
	return vdk_physics::toVektor(static_cast<physx::PxRigidDynamic*>(_mActor)->getAngularVelocity());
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

void vdk_physics::RigidBody::onDestroy()
{
	if (_mActor) {
		_mActor = nullptr;
	}
}

void vdk_physics::RigidBody::setGravityEnabled(bool active)
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
	{
		static_cast<physx::PxRigidDynamic*>(_mActor)->setActorFlag( physx::PxActorFlag::eDISABLE_GRAVITY, active );
	}
}
