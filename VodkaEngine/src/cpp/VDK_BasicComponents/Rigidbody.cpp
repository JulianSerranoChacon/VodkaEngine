#include "RigidBody.h"

#include <PxPhysics.h>
#include <PxRigidActor.h>
#include <extensions/PxRigidBodyExt.h>
#include <PxRigidStatic.h>
#include <PxRigidDynamic.h>

#include "VDK_Physics/PhysicsManager.h"
#include "Collider.h"
#include "DebugMain.h"

vdk_physics::RigidBody::RigidBody() : Component()
{
	_bodyType = vdk_physics::RigidBodyType::DYNAMIC;
	_mActor = nullptr;
}

vdk_physics::RigidBody::~RigidBody()
{
}

void vdk_physics::RigidBody::update()
{
	physx::PxVec3 v = _mActor->getGlobalPose().p;
	vdk_debug::log( "x: " + std::to_string( v.x ) +
					" y: " + std::to_string( v.y ) +
					" z: " + std::to_string( v.z ));
}

void vdk_physics::RigidBody::createRigidBody( RigidBodyType type, float mass )
{
	vdk_physics::PhysicsManager* phMan = vdk_physics::PhysicsManager::getInstance();

	//TODO assert
	assert( getGameObject()->hasComponent<vdk_physics::Collider>() && "Un RigidBody debe tener un Collider para funcionar" );



	switch (type) {
	case RigidBodyType::DYNAMIC: {
		phMan->setDynamicBody( getGameObject()->getComponent<vdk_physics::Collider>()->_mActor );
		_mActor = getGameObject()->getComponent<vdk_physics::Collider>()->_mActor;
		setMass( mass );
		physx::PxRigidBodyExt::updateMassAndInertia( *static_cast<physx::PxRigidDynamic*>(_mActor), 0.15 );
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

	float mass = std::get<float>( map.at( "mass" ).getBasicValue().value() );

	int type = std::get<int>( map.at( "myBodyType" ).getBasicValue().value() );

	RigidBodyType rbType = (RigidBodyType)type;

	createRigidBody( rbType, mass );
}


void vdk_physics::RigidBody::addForce( float fX, float fY, float fZ )
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
	{
		static_cast<physx::PxRigidDynamic*>(_mActor)->addForce( { fX,fY,fZ }, physx::PxForceMode::eIMPULSE );
	}
}

void vdk_physics::RigidBody::setVelocity( float fX, float fY, float fZ )
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
		static_cast<physx::PxRigidDynamic*>(_mActor)->setLinearVelocity( { fX,fY,fZ } );
	else
		static_cast<physx::PxRigidStatic*>(_mActor)->setGlobalPose( { fX,fY,fZ } );
}

void vdk_physics::RigidBody::setAngularVelocity( float fX, float fY, float fZ )
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
		static_cast<physx::PxRigidDynamic*>(_mActor)->setAngularVelocity( { fX,fY,fZ } );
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

void vdk_physics::RigidBody::freezeRotationX( bool freezeX )
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
		static_cast<physx::PxRigidDynamic*>(_mActor)->setRigidDynamicLockFlags( physx::PxRigidDynamicLockFlag::eLOCK_ANGULAR_X );
}

void vdk_physics::RigidBody::freezeRotationY( bool freezeY )
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
		static_cast<physx::PxRigidDynamic*>(_mActor)->setRigidDynamicLockFlags( physx::PxRigidDynamicLockFlag::eLOCK_ANGULAR_Y );
}

void vdk_physics::RigidBody::freezeRotationZ( bool freezeZ )
{
	if (_mActor->is<physx::PxRigidDynamic>() && _bodyType == RigidBodyType::DYNAMIC)
		static_cast<physx::PxRigidDynamic*>(_mActor)->setRigidDynamicLockFlags( physx::PxRigidDynamicLockFlag::eLOCK_ANGULAR_Z );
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
