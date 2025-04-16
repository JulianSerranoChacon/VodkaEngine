#include "RigidBody.h"

#include <PxPhysics.h>
#include <PxRigidActor.h>
#include <extensions/PxRigidBodyExt.h>
#include <PxRigidStatic.h>
#include <PxRigidDynamic.h>

#include "VDK_Physics/PhysicsManager.h"
#include "Collider.h"
#include "VDK_Debug/DebugMain.h"
#include "Vektor.h"

#include <cassert>

vdk_physics::RigidBody::RigidBody() : Component()
{
	_bodyType = vdk_physics::RigidBodyType::DYNAMIC;
	_mActor = nullptr;
	mass = 0.0f;
	damping = 0.0f;
	useDamping = false;
}

vdk_physics::RigidBody::~RigidBody()
{
}

void vdk_physics::RigidBody::awake()
{
	createRigidBody(_bodyType, mass, useDamping, damping);
}

void vdk_physics::RigidBody::update()
{
	physx::PxVec3 v = _mActor->getGlobalPose().p;
	//vdk_debug::log( "x: " + std::to_string( v.x ) +
	//				" y: " + std::to_string( v.y ) +
	//				" z: " + std::to_string( v.z ));
	//physx::PxQuat r = _mActor->getGlobalPose().q;
	//vdk_debug::log("Rx: " + std::to_string(r.x) +
	//	" Ry: " + std::to_string(r.y) +
	//	" Rz: " + std::to_string(r.z));
}

void vdk_physics::RigidBody::createRigidBody(RigidBodyType type, float mass, bool useDamping, float dampingD)
{
	vdk_physics::PhysicsManager* phMan = vdk_physics::PhysicsManager::getInstance();

	//TODO assert
	assert( getGameObject()->hasComponent<vdk_physics::Collider>() && "Un RigidBody debe tener un Collider para funcionar" );



	switch (type) {
	case RigidBodyType::DYNAMIC: {
		phMan->setDynamicBody( getGameObject()->getComponent<vdk_physics::Collider>()->_mActor );
		_mActor = getGameObject()->getComponent<vdk_physics::Collider>()->_mActor;

		setMass(mass);
		physx::PxRigidBodyExt::updateMassAndInertia( *static_cast<physx::PxRigidDynamic*>(_mActor), 0.15 );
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
		phMan->setStaticBody( getGameObject()->getComponent<vdk_physics::Collider>()->_mActor );
		_mActor = getGameObject()->getComponent<vdk_physics::Collider>()->_mActor;
		break;
	}
	}
}

void vdk_physics::RigidBody::initSerializedFields(
	std::unordered_map<std::string, vdk_EC::SerializedObject> const& map )
{

	vdk_debug::log( "Inicializando Campos de RigidBody" );

	mass = std::get<float>( map.at( "mass" ).getBasicValue().value() );

	int type = std::get<int>( map.at( "rigidbodyType" ).getBasicValue().value() );

	useDamping = std::get<bool>(map.at("useDamping").getBasicValue().value());


	damping = std::get<float>(map.at("damping").getBasicValue().value());

	_bodyType = (RigidBodyType)type;
}


void vdk_physics::RigidBody::addForce(vdk_Utils::Vektor3 force)
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
	{
		static_cast<physx::PxRigidDynamic*>(_mActor)->addForce( {force.getX(), force.getY(), force.getZ()}, physx::PxForceMode::eIMPULSE);
	}
}

void  vdk_physics::RigidBody::addTorque(vdk_Utils::Vektor3 torque)
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
	{
		static_cast<physx::PxRigidDynamic*>(_mActor)->addTorque({ torque.getX(), torque.getY(), torque.getZ() }, physx::PxForceMode::eIMPULSE);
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
