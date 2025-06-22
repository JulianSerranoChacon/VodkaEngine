#include "PhysicsManager.h"

#include <extensions/PxDefaultAllocator.h>
#include <extensions/PxDefaultCpuDispatcher.h>
#include <extensions/PxDefaultErrorCallback.h>
#include <extensions/PxDefaultSimulationFilterShader.h>
#include <extensions/PxRigidBodyExt.h>

#include <foundation/PxFoundation.h>
#include <foundation/PxPhysicsVersion.h>
#include <foundation/PxTransform.h>

#include <common/PxTolerancesScale.h>
#include <geometry/PxBoxGeometry.h>
#include <pvd/PxPvdTransport.h>

#include <PxPhysics.h>
#include <PxScene.h>
#include <PxSceneDesc.h>

#include <PxActor.h>
#include <PxRigidDynamic.h>
#include <PxRigidStatic.h>

#include <filesystem>

#include <vector>

#include <fstream>

#include "DebugMain.h"
#include "VdkException.h"

physx::PxDefaultAllocator gAllocator;
physx::PxDefaultErrorCallback gErrorCallback;

vdk_physics::PhysicsManager* vdk_physics::PhysicsManager::_instance = nullptr;

vdk_physics::PhysicsManager* vdk_physics::PhysicsManager::getInstance()
{
	return _instance;
}

void vdk_physics::PhysicsManager::init()
{
	if (_instance == nullptr)
	{
		vdk_debug::log(vdk_debug::getLoc(), "Inicalizando Modulo de fisica..." );
		//_instance = new PhysicsManager();
		PhysicsManager* temp = new PhysicsManager();

		try {
			temp->initPriv();
		}
		catch (...) {
			delete temp;
			throw;
		}

		_instance = temp;
		vdk_debug::log(vdk_debug::getLoc(), "Modulo de fisica inicializado" );
	}
}

VDK_API void vdk_physics::PhysicsManager::initPriv()
{
	// inicializaciones necesarias...
	PX_UNUSED(true);

	_foundation = PxCreateFoundation(PX_PHYSICS_VERSION, gAllocator, gErrorCallback);
	if (!_foundation)
	{
		throw vdk_Utils::VdkException("Fallo al inicializar foundation");
	}

	_physics = PxCreatePhysics(PX_PHYSICS_VERSION, *_foundation,
		physx::PxTolerancesScale(), true);
	if (!_physics)
	{
		throw vdk_Utils::VdkException("Fallo al inicializar Physx");
	}

	_dispatcher = physx::PxDefaultCpuDispatcherCreate(2);
}

void vdk_physics::PhysicsManager::close()
{
	if (_instance != nullptr) {
		vdk_debug::log(vdk_debug::getLoc(), "Cerrando Modulo de fisica..." );
		for (auto sc : _instance->_scenes)
		{
			sc.second.first->release();
		}

		if (_instance->_dispatcher)
			_instance->_dispatcher->release();

		if (_instance->_physics)
			_instance->_physics->release();

		if (_instance->_foundation)
			_instance->_foundation->release();

		delete _instance;
		vdk_debug::log(vdk_debug::getLoc(), "Modulo de fisica cerrado" );
	}
}

void vdk_physics::PhysicsManager::configCollisionLayers( const std::string& path )
{
	std::ifstream file( path.c_str() );

	if (file.is_open())
	{
		std::string fileData;
		uint32_t layerMask;
		file >> fileData;
		if (fileData != "DEFAULT:")
			throw vdk_Utils::VdkException( "El formato del archivo de capas no es valido" );

		file >> fileData;
		if (std::stoi( fileData ) == 0)
			layerMask = 0;
		else if (std::stoi( fileData ) == 1)
			layerMask = UINT32_MAX;
		else
			throw vdk_Utils::VdkException( "Capa por defecto no valida" );

		//rellenamos la matriz con la capa por defecto
		for (int i = 0; i < MAX_NUM_COLLISION_LAYERS; i++)
		{
			_collisionLayersMatrix.push_back( layerMask );
		}

		if (file >> fileData)
		{
			if (fileData == "EXCEPTIONS:")
			{
				int layer1, layer2;
				char op;
				while (!file.eof())
				{
					file >> layer1 >> op >> layer2;

					if ((layer1 < 0 || layer1 > 31) || (layer2 < 0 || layer2 > 31))
						throw vdk_Utils::VdkException( "Se esta intentando hacer una operacion sobre una capa que no existe" );

					switch (op)
					{
					case '+':
						//debemos hacer las operaciones en ambas capas para que la matriz de colisiones este bien
						_collisionLayersMatrix[layer1] = _collisionLayersMatrix[layer1] | (1 << layer2);
						_collisionLayersMatrix[layer2] = _collisionLayersMatrix[layer2] | (1 << layer1);
						break;
					case '-':
						_collisionLayersMatrix[layer1] = _collisionLayersMatrix[layer1] & ~(1 << layer2);
						_collisionLayersMatrix[layer2] = _collisionLayersMatrix[layer2] & ~(1 << layer1);
						break;
					default:
						throw vdk_Utils::VdkException( "Operacion de capas no valida" );
						break;
					}
				}
			}
			else
				throw vdk_Utils::VdkException( "Formato de archivo de capas no valido" );
		}
	}
	else
		throw vdk_Utils::VdkException( "No se ha abierto el archivo de configuracion de capas" );

	file.close();
}

void vdk_physics::PhysicsManager::UpdatePhysics( bool interactive, double t )
{
	PX_UNUSED( interactive );

	for (auto& sc : _scenes)
	{
		if (sc.second.second) {
			sc.second.first->flushSimulation();
			sc.second.first->simulate( (physx::PxReal)t );
			sc.second.first->fetchResults( true );
		}
	}
}

void vdk_physics::PhysicsManager::cleanupPhysics( bool interactive )
{
	PX_UNUSED( interactive );
	// -----------------------------------------------------
	for (auto& sc : _scenes)
	{
		sc.second.first->release();
	}
	_dispatcher->release();
	// -----------------------------------------------------
	_physics->release();
	_foundation->release();
}

physx::PxFilterFlags customFilterShader( physx::PxFilterObjectAttributes attributes0,
										 physx::PxFilterData filterData0, physx::PxFilterObjectAttributes attributes1, physx::PxFilterData filterData1,
										 physx::PxPairFlags& pairFlags, const void* constantBlock, physx::PxU32 constantBlockSize )
{
	uint32_t layer0 = (1 << filterData0.word0);
	uint32_t layer1Mask = vdk_physics::PhysicsManager::getInstance()->getLayerMask( filterData1.word0 );

	uint32_t aux = layer0 & layer1Mask;
	if (aux == 0)
	{
		return physx::PxFilterFlag::eKILL;
	}

	if (physx::PxFilterObjectIsTrigger( attributes0 ) || physx::PxFilterObjectIsTrigger( attributes1 ))
	{
		pairFlags = physx::PxPairFlag::eTRIGGER_DEFAULT;
		return physx::PxFilterFlag::eDEFAULT;
	}

	pairFlags = physx::PxPairFlag::eCONTACT_DEFAULT | physx::PxPairFlag::eNOTIFY_TOUCH_FOUND | physx::PxPairFlag::eNOTIFY_TOUCH_LOST | physx::PxPairFlag::eDETECT_CCD_CONTACT | physx::PxPairFlag::eNOTIFY_TOUCH_CCD;
	return physx::PxFilterFlag::eDEFAULT;
}

VDK_API void vdk_physics::PhysicsManager::createPhysicScene( const SceneId& id )
{
	physx::PxSceneDesc sceneDesc( _physics->getTolerancesScale() );
	sceneDesc.gravity = physx::PxVec3( 0.f, -9.8f, 0.0f );
	sceneDesc.cpuDispatcher = _dispatcher;
	//sceneDesc.filterShader = physx::PxDefaultSimulationFilterShader;
	sceneDesc.filterShader = customFilterShader;
	sceneDesc.flags |= physx::PxSceneFlag::eENABLE_CCD;
	// sceneDesc.simulationEventCallback = &gContactReportCallback;
	physx::PxScene* scene = _physics->createScene( sceneDesc );
	scene->setSimulationEventCallback( this );
	// nos guardamos el id de la escena
	scene->userData = (void*)&id;
	_scenes.insert( std::pair( id, std::pair(scene,true) ) );
}

VDK_API void vdk_physics::PhysicsManager::freePhysicScene( const SceneId& id )
{
	_scenes[id].first->release();
	_scenes.erase( id );
}

VDK_API physx::PxRigidActor*
vdk_physics::PhysicsManager::createDinamicRigidbody( const SceneId& id )
{
	physx::PxRigidDynamic* rigDin =
		_physics->createRigidDynamic( physx::PxTransform( physx::PxIDENTITY() ) );
	_scenes[id].first->addActor( *rigDin );
	return rigDin;
}

VDK_API physx::PxRigidActor*
vdk_physics::PhysicsManager::createStaticRigidbody( const SceneId& id )
{
	physx::PxRigidStatic* rigStat =
		_physics->createRigidStatic( physx::PxTransform( physx::PxIDENTITY() ) );
	_scenes[id].first->addActor( *rigStat );
	return rigStat;
}

VDK_API void vdk_physics::PhysicsManager::setStaticBody( physx::PxRigidActor*& actor ) const
{
	if (actor->getType() == physx::PxActorType::eRIGID_STATIC)
		return;

	// crea un rigid static
	physx::PxRigidStatic* rigStatic = _physics->createRigidStatic( actor->getGlobalPose() );

	physx::PxShape** buffer = (physx::PxShape**)malloc( sizeof( physx::PxShape* ) * actor->getNbShapes() );
	actor->getShapes( buffer, actor->getNbShapes() );

	if (buffer != nullptr) {
		for (unsigned int i = 0; i < actor->getNbShapes(); i++)
		{
			rigStatic->attachShape( *buffer[i] );
			actor->detachShape( *buffer[i] );
		}
	}
	rigStatic->userData = actor->userData;

	// eliminamos el rigid body anterior
	physx::PxScene* sc = actor->getScene();
	actor->getScene()->removeActor( *actor );
	actor->release();
	actor = rigStatic;
	sc->addActor( *rigStatic );
	free( buffer );
}

VDK_API void vdk_physics::PhysicsManager::setDynamicBody( physx::PxRigidActor*& actor ) const
{
	if (actor->getType() == physx::PxActorType::eRIGID_DYNAMIC)
		return;

	// crea un rigid static
	physx::PxRigidDynamic* rigDyn = _physics->createRigidDynamic( actor->getGlobalPose() );

	physx::PxShape** buffer = (physx::PxShape**)malloc( sizeof( physx::PxShape* ) * actor->getNbShapes() );
	actor->getShapes( buffer, actor->getNbShapes() );

	if (buffer != nullptr) {
		for (unsigned int i = 0; i < actor->getNbShapes(); i++)
		{
			rigDyn->attachShape( *buffer[i] );
			actor->detachShape( *buffer[i] );
		}
	}
	rigDyn->userData = actor->userData;

	// eliminamos el rigid body anterior
	physx::PxScene* sc = actor->getScene();
	actor->getScene()->removeActor( *actor );
	actor->release();
	actor = rigDyn;
	sc->addActor( *actor );
	free( buffer );
}

VDK_API physx::PxShape* vdk_physics::PhysicsManager::createShape( const ShapeData& data,
																  const MaterialData& material, int collisionLayer )
{
	physx::PxShape* shape = nullptr;
	physx::PxGeometryHolder geom = physx::PxGeometryHolder();
	switch (data.type)
	{
	case ShapeType::BOX:
		geom = physx::PxBoxGeometry( data.box.hx, data.box.hy, data.box.hz );
		break;
	case ShapeType::CAPSULE:
		geom = physx::PxCapsuleGeometry( data.capsule.radious, data.capsule.halfHeight );
		break;
	case ShapeType::SPHERE:
		geom = physx::PxSphereGeometry( data.sphere.radious );
		break;
	default:
		break;
	}

	physx::PxMaterial* mat = _physics->createMaterial(
		material.staticFriction, material.dynamicFriction, material.restitution );

	shape = _physics->createShape( geom.any(), *mat );
	if (shape != nullptr) {
		physx::PxFilterData filterData;
		filterData.word0 = collisionLayer;
		shape->setSimulationFilterData( filterData );

		physx::PxFilterData queryFilterData;
		queryFilterData.word0 = (1 << collisionLayer);
		shape->setQueryFilterData( queryFilterData );
	}
	else {
		vdk_debug::warning(vdk_debug::getLoc(), "No se pudo crear la shape correspondiente" );
		return nullptr;
	}

	return shape;
}

VDK_API void vdk_physics::PhysicsManager::scaleShape( physx::PxShape& shape,
													  vdk_Utils::Vektor3 scale )
{
	physx::PxGeometryHolder h = shape.getGeometry();

	switch (h.getType())
	{
	case physx::PxGeometryType::eSPHERE:
		h.sphere().radius *= toPxVec( scale ).maxElement();
		break;
	case physx::PxGeometryType::ePLANE:
		break;
	case physx::PxGeometryType::eCAPSULE:
		h.capsule().halfHeight *= toPxVec( scale ).y / 2;
		h.capsule().radius *= std::max( toPxVec( scale ).x, toPxVec( scale ).z );
		break;
	case physx::PxGeometryType::eBOX:
		h.box().halfExtents.x *= toPxVec( scale ).x;
		h.box().halfExtents.y *= toPxVec( scale ).y;
		h.box().halfExtents.z *= toPxVec( scale ).z;
		break;
	case physx::PxGeometryType::eINVALID:
	case physx::PxGeometryType::eGEOMETRY_COUNT:
		PX_ASSERT( 0 );
	}
}

VDK_API bool vdk_physics::PhysicsManager::raycast( const SceneId& sceneId, const vdk_Utils::Vektor3& origin, const vdk_Utils::Vektor3& direction, float distance, RaycastHitData* hit, int layer )
{
	physx::PxQueryFilterData filterData;
	filterData.flags |= physx::PxQueryFlag::ePREFILTER | physx::PxQueryFlag::eDYNAMIC | physx::PxQueryFlag::eSTATIC; //hay que especificar que incluya objetos estaticos y dinamicos y que use el filtro custom
	if (layer == -1) //por defecto colisionara con todas las capas
		filterData.data.word0 = UINT32_MAX;
	else if (layer >= 0 && layer < MAX_NUM_COLLISION_LAYERS)
		filterData.data.word0 = _collisionLayersMatrix[layer];
	else
		throw vdk_Utils::VdkException( "La capa en la que se esta intentando lanzar el raycast no existe" );

	physx::PxRaycastBuffer hitData;
	bool hitResult = _scenes[sceneId].first->raycast( toPxVec( origin ), toPxVec( direction ).getNormalized(), distance, hitData, physx::PxHitFlag::eDEFAULT, filterData, &_raycastFilter );

	if (hitResult && hit != nullptr) //si hay hit y queremos los datos del hit
	{
		hit->position = toVektor( hitData.block.position );
		hit->normal = toVektor( hitData.block.normal );
		hit->distance = hitData.block.distance;
		hit->objectUid = *static_cast<uint32_t*>(hitData.block.actor->userData);
	}

	return hitResult;
}

VDK_API void vdk_physics::PhysicsManager::setActivePhysicScene(const SceneId& id,bool active)
{
	_scenes[id].second = active;
}

VDK_API void vdk_physics::PhysicsManager::addActorToScene(const SceneId& id,physx::PxActor& actor)
{
	try {
		if (actor.getScene() == nullptr) {
			_scenes.at(id).first->addActor(actor);
		}
	}
	catch (std::out_of_range e) {
		vdk_debug::warning(vdk_debug::getLoc(), "La escena {} no se encuentra en la lista de escenas fisicas", id.value());
	}
}

vdk_physics::CollisionData
vdk_physics::PhysicsManager::generateCollisonData( physx::PxActor* object, physx::PxActor* other,
												   physx::PxPairFlags flags )
{
	vdk_physics::CollisionData data;

	// identificamos de que escena proviene
	physx::PxScene* scene = object->getScene();
	if (!scene) {
		scene = other->getScene();
	}
	data.sceneId = *static_cast<SceneId*>(scene->userData);

	// identificamos los miembros de la colision
	data.objectUid = *static_cast<uint32_t*>(object->userData);
	data.otherUid = *static_cast<uint32_t*>(other->userData);

	if (flags & physx::PxPairFlag::eNOTIFY_TOUCH_FOUND)
	{
		data.type = vdk_physics::CollisonType::COLLISON_ENTER;
	}
	else if (flags & physx::PxPairFlag::eNOTIFY_TOUCH_LOST)
	{
		data.type = vdk_physics::CollisonType::COLLISON_EXIT;
	}

	data.linearVelocity = other->is<physx::PxRigidDynamic>()
		? toVektor( other->is<physx::PxRigidDynamic>()->getLinearVelocity() )
		: toVektor( physx::PxVec3( physx::PxZero ) );

	data.angularVelocity = other->is<physx::PxRigidDynamic>()
		? toVektor( other->is<physx::PxRigidDynamic>()->getAngularVelocity() )
		: toVektor( physx::PxVec3( physx::PxZero ) );

	return data;
}

vdk_physics::CollisionData
vdk_physics::PhysicsManager::generateTriggerData( physx::PxActor* object, physx::PxActor* other,
												  physx::PxPairFlag::Enum flag )
{
	vdk_physics::CollisionData data;

	// identificamos de que escena proviene

	physx::PxScene* scene = object->getScene();
	if (!scene) {
		scene = other->getScene();
	}
	data.sceneId = *static_cast<SceneId*>(scene->userData);

	// identificamos los miembros de la colision
	data.objectUid = *static_cast<uint32_t*>(object->userData);
	data.otherUid = *static_cast<uint32_t*>(other->userData);

	if (flag == physx::PxPairFlag::eNOTIFY_TOUCH_FOUND)
	{
		data.type = vdk_physics::CollisonType::TRIGGER_ENTER;
	}
	else if (flag == physx::PxPairFlag::eNOTIFY_TOUCH_LOST)
	{
		data.type = vdk_physics::CollisonType::TRIGGER_EXIT;
	}

	data.linearVelocity = other->is<physx::PxRigidDynamic>()
		? toVektor( other->is<physx::PxRigidDynamic>()->getLinearVelocity() )
		: toVektor( physx::PxVec3( physx::PxZero ) );

	data.angularVelocity = other->is<physx::PxRigidDynamic>()
		? toVektor( other->is<physx::PxRigidDynamic>()->getAngularVelocity() )
		: toVektor( physx::PxVec3( physx::PxZero ) );

	return data;
}

void vdk_physics::PhysicsManager::onConstraintBreak( physx::PxConstraintInfo* constraints,
													 physx::PxU32 count )
{
}

void vdk_physics::PhysicsManager::onWake( physx::PxActor** actors, physx::PxU32 count )
{
}

void vdk_physics::PhysicsManager::onSleep( physx::PxActor** actors, physx::PxU32 count )
{
}

void vdk_physics::PhysicsManager::onContact( const physx::PxContactPairHeader& pairHeader,
											 const physx::PxContactPair* pairs, physx::PxU32 nbPairs )
{
	physx::PxActor* actorA = pairHeader.actors[0];
	physx::PxActor* actorB = pairHeader.actors[1];
	for (unsigned int i = 0; i < nbPairs; i++)
	{
		if ((pairs[i].events & physx::PxPairFlag::eNOTIFY_TOUCH_FOUND) ||
			 (pairs[i].events & physx::PxPairFlag::eNOTIFY_TOUCH_LOST))
		{

			CollisionData dataA = generateCollisonData( actorA, actorB, pairs[i].events );
			CollisionData dataB = generateCollisonData( actorB, actorA, pairs[i].events );

			collisionBuffer.push( dataA );
			collisionBuffer.push( dataB );
		}
	}
}

void vdk_physics::PhysicsManager::onTrigger( physx::PxTriggerPair* pairs, physx::PxU32 count )
{

	for (unsigned int i = 0; i < count; i++)
	{
		CollisionData dataA =
			generateTriggerData( pairs[i].triggerActor, pairs[i].otherActor, pairs[i].status );

		collisionBuffer.push( dataA );
	}
}

void vdk_physics::PhysicsManager::onAdvance( const physx::PxRigidBody* const* bodyBuffer,
											 const physx::PxTransform* poseBuffer,
											 const physx::PxU32 count )
{
}

physx::PxQueryHitType::Enum vdk_physics::CustomRaycastFilter::preFilter( const physx::PxFilterData& filterData,
																		 const physx::PxShape* shape, const physx::PxRigidActor* actor, physx::PxHitFlags& queryFlags )
{
	if (((filterData.word0 & shape->getQueryFilterData().word0) == 0)) //aplicar la mascara de la capa en la que esta el raycast sobre la capa del objeto
		return physx::PxQueryHitType::eNONE;

	return physx::PxQueryHitType::eBLOCK;
}

physx::PxQueryHitType::Enum vdk_physics::CustomRaycastFilter::postFilter( const physx::PxFilterData& filterData,
																		  const physx::PxQueryHit& hit, const physx::PxShape* shape, const physx::PxRigidActor* actor )
{
	return physx::PxQueryHitType::eNONE; //no hace nada y no se llama nunca pero estaba obligado a sobreescribirlo
}

// vdk_physics::RigidBody* vdk_physics::PhysicsManager::createRigidBodyDynamic(std::vector<float>
// pos, std::vector<float> geoB, float mass)
//{
//	vdk_physics::RigidBody* solidoDinamico = new vdk_physics::RigidBody();
//	solidoDinamico->createRigidBody(vdk_physics::RigidBodyType::DYNAMIC, scene_, _physics,
// gMaterial,
// pos, geoB, mass); 	return solidoDinamico;
//	//solidoDinamico = _physics->createRigidDynamic(physx::PxTransform(0, 0, 0));
//
//	////solidoDinamico->setLinearVelocity({ 0,0,0 });
//	////solidoDinamico->setAngularVelocity({ 0,0,0 });
//
//	//PxShape* shape = _physics->createShape(physx::PxBoxGeometry(10, 10, 10), *gMaterial);
//	//solidoDinamico->attachShape(*shape);
//	////static_cast<physx::PxRigidDynamic*>(solidoDinamico)->;
//	//physx::PxRigidBodyExt::updateMassAndInertia(*solidoDinamico, 0.15);
//	//solidoDinamico->setMass(10);
//	//scene_->addActor(*solidoDinamico);
// }
//
// vdk_physics::RigidBody* vdk_physics::PhysicsManager::createRigidBodyStatic(std::vector<float>
// pos, std::vector<float> geoB)
//{
//	vdk_physics::RigidBody* solidoEstatico = new vdk_physics::RigidBody();
//	solidoEstatico->createRigidBody(vdk_physics::RigidBodyType::STATIC, scene_, _physics,
// gMaterial, { 0,-40,0 }, { 100,10,100 }, 0); 	return solidoEstatico;
//	/*solidoEstatico = _physics->createRigidStatic(physx::PxTransform(0, -40, 0));
//	PxShape* shape2 = _physics->createShape(physx::PxBoxGeometry(10, 10, 10), *gMaterial);
//	solidoEstatico->attachShape(*shape2);
//	scene_->addActor(*solidoEstatico);*/
// }
