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
#include <pvd/PxPvd.h>

// Esto es para crear objetos en la escena y luego ver su comportamiento, a futuro no estara aqui
#include <PxActor.h>
#include <PxRigidDynamic.h>
#include <PxRigidStatic.h>

#include <filesystem>
#include <iostream>

#include <ctype.h>

#include <vector>

#include <iostream>

#include "DebugMain.h"

physx::PxDefaultAllocator gAllocator;
physx::PxDefaultErrorCallback gErrorCallback;

vdk_physics::PhysicsManager *vdk_physics::PhysicsManager::_instance = nullptr;

vdk_physics::PhysicsManager *vdk_physics::PhysicsManager::getInstance()
{
    return _instance;
}

void vdk_physics::PhysicsManager::init()
{
    if(_instance == nullptr)
    {
        _instance = new PhysicsManager();

        PX_UNUSED(true);

        _instance->_foundation = PxCreateFoundation(PX_PHYSICS_VERSION, gAllocator, gErrorCallback);
        if(!_instance->_foundation)
        {
            vdk_debug::error("Fallo al inicializar foundation");
        }

        _instance->_physics = PxCreatePhysics(PX_PHYSICS_VERSION, *_instance->_foundation,
                                              physx::PxTolerancesScale(), true);
        if(!_instance->_physics)
        {
            vdk_debug::error("Fallo al inicializar Physx");
        }

        _instance->_dispatcher = physx::PxDefaultCpuDispatcherCreate(2);
        // inicializaciones necesarias...
    }
}

void vdk_physics::PhysicsManager::close()
{

    for(auto sc : _instance->_scenes)
    {
        sc.second->release();
    }
    _instance->_dispatcher->release();
    _instance->_physics->release();
    _instance->_foundation->release();
}

void vdk_physics::PhysicsManager::initPhysics()
{
    PX_UNUSED(true);

    _foundation = PxCreateFoundation(PX_PHYSICS_VERSION, gAllocator, gErrorCallback);
    if(!_foundation)
    {
        vdk_debug::error("Fallo al inicializar foundation");
    }

    _physics = PxCreatePhysics(PX_PHYSICS_VERSION, *_foundation, physx::PxTolerancesScale(), true);
    if(!_physics)
    {
        vdk_debug::error("Fallo al inicializar Physx");
    }

    _dispatcher = physx::PxDefaultCpuDispatcherCreate(2);
}

void vdk_physics::PhysicsManager ::updatePhyscis(bool interactive, double t)
{
    PX_UNUSED(interactive);

    for(auto sc : _scenes)
    {
        sc.second->simulate(t);
        sc.second->fetchResults(true);
    }
}

void vdk_physics::PhysicsManager::cleanupPhysics(bool interactive)
{
    PX_UNUSED(interactive);
    // -----------------------------------------------------
    for(auto sc : _scenes)
    {
        sc.second->release();
    }
    _dispatcher->release();
    // -----------------------------------------------------
    _physics->release();
    _foundation->release();
}

VDK_API void vdk_physics::PhysicsManager::createPhysicScene(const SceneId &id)
{
    physx::PxSceneDesc sceneDesc(_physics->getTolerancesScale());
    sceneDesc.gravity = physx::PxVec3(0.f, 9.8f, 0.0f);
    sceneDesc.cpuDispatcher = _dispatcher;
    sceneDesc.filterShader = physx::PxDefaultSimulationFilterShader;
    // sceneDesc.simulationEventCallback = &gContactReportCallback;
    physx::PxScene *scene = _physics->createScene(sceneDesc);
    // nos guardamos el id de la escena
    scene->userData = (void *)&id;
    _scenes.insert(std::pair(id, scene));
}

VDK_API void vdk_physics::PhysicsManager::freePhysicScene(const SceneId &id)
{
    _scenes[id]->release();
    _scenes.erase(id);
}

VDK_API physx::PxRigidActor *
vdk_physics::PhysicsManager::createDinamicRigidbody(const SceneId &id)
{
    physx::PxRigidDynamic *rigDin =
        _physics->createRigidDynamic(physx::PxTransform(physx::PxIDENTITY()));
    _scenes[id]->addActor(*rigDin);
    return rigDin;
}

VDK_API physx::PxRigidActor *
vdk_physics::PhysicsManager::createStaticRigidbody(const SceneId &id)
{
    physx::PxRigidStatic *rigStat =
        _physics->createRigidStatic(physx::PxTransform(physx::PxIDENTITY()));
    _scenes[id]->addActor(*rigStat);
    return rigStat;
}

VDK_API void vdk_physics::PhysicsManager::setStaticBody(physx::PxRigidActor *actor) const
{
    if(actor->getType() == physx::PxActorType::eRIGID_STATIC)
        return;

    // crea un rigid static
    physx::PxRigidStatic *rigStatic = _physics->createRigidStatic(actor->getGlobalPose());

    physx::PxShape *buffer;
    actor->getShapes(&buffer, actor->getNbShapes());

    for(int i = 0; i < actor->getNbShapes(); i++)
    {
        rigStatic->attachShape(buffer[i]);
        actor->detachShape(buffer[i]);
    }

    // eliminamos el rigid body anterior
    actor->getScene()->removeActor(*actor);
    actor->release();
}

VDK_API void vdk_physics::PhysicsManager::setDynamicBody(physx::PxRigidActor *actor) const
{
    if(actor->getType() == physx::PxActorType::eRIGID_DYNAMIC)
        return;

    // crea un rigid static
    physx::PxRigidDynamic *rigDyn = _physics->createRigidDynamic(actor->getGlobalPose());

    physx::PxShape *buffer;
    actor->getShapes(&buffer, actor->getNbShapes());

    for(int i = 0; i < actor->getNbShapes(); i++)
    {
        rigDyn->attachShape(buffer[i]);
        actor->detachShape(buffer[i]);
    }
    // eliminamos el rigid body anterior
    actor->getScene()->removeActor(*actor);
    actor->release();
}

VDK_API physx::PxShape *vdk_physics::PhysicsManager::createShape(const ShapeData &data,
                                                                 const MaterialData &material)
{
    physx::PxShape *shape = nullptr;
    physx::PxGeometryHolder geom = physx::PxGeometryHolder();
    switch(data.type)
    {
        case ShapeType::BOX:
            geom = physx::PxBoxGeometry(data.box.hx, data.box.hy, data.box.hz);
            break;
        case ShapeType::CAPSULE:
            geom = physx::PxCapsuleGeometry(data.capsule.radious, data.capsule.halfHeight);
            break;
        case ShapeType::SPHERE:
            geom = physx::PxSphereGeometry(data.sphere.radious);
            break;
        default:
            break;
    }

    physx::PxMaterial *mat = _physics->createMaterial(
        material.staticFriction, material.dynamicFriction, material.restitution);

    shape = _physics->createShape(geom.any(), *mat);
    return shape;
}

VDK_API void vdk_physics::PhysicsManager::scaleShape(physx::PxShape &shape,
                                                     vdk_Utils::Vektor3 scale)
{
    physx::PxGeometryHolder h = shape.getGeometry();

    switch(h.getType())
    {
        case physx::PxGeometryType::eSPHERE:
            h.sphere().radius *= toPxVec(scale).maxElement();
            break;
        case physx::PxGeometryType::ePLANE:
            break;
        case physx::PxGeometryType::eCAPSULE:
            h.capsule().halfHeight *= toPxVec(scale).y / 2;
            h.capsule().radius *= std::max(toPxVec(scale).x, toPxVec(scale).z);
            break;
        case physx::PxGeometryType::eBOX:
            h.box().halfExtents.x *= toPxVec(scale).x;
            h.box().halfExtents.y *= toPxVec(scale).y;
            h.box().halfExtents.z *= toPxVec(scale).z;
            break;
        case physx::PxGeometryType::eINVALID:
        case physx::PxGeometryType::eGEOMETRY_COUNT:
            PX_ASSERT(0);
    }
}

VDK_API bool vdk_physics::PhysicsManager::raycast(const SceneId &sceneId, const vdk_Utils::Vektor3 &origin, const vdk_Utils::Vektor3 &direction, float distance, RaycastHitData &hit)
{
    physx::PxRaycastBuffer hitData;
    bool hitResult = _scenes[sceneId]->raycast(toPxVec(origin), toPxVec(direction), distance, hitData);

    hit.position = toVektor(hitData.block.position);
    hit.normal = toVektor(hitData.block.normal);
    hit.distance = hitData.block.distance;
    hit.objectUid = *static_cast<uint32_t *>(hitData.block.actor->userData);

    return hitResult;
}

vdk_physics::CollisionData
vdk_physics::PhysicsManager::generateCollisonData(physx::PxActor *object, physx::PxActor *other,
                                                  physx::PxPairFlags flags)
{
    vdk_physics::CollisionData data;

    // identificamos de que escena proviene
    data.sceneId = *static_cast<SceneId *>(object->getScene()->userData);

    // identificamos los miembros de la colision
    data.objectUid = *static_cast<uint32_t *>(object->userData);
    data.otherUid = *static_cast<uint32_t *>(other->userData);

    if(flags & physx::PxPairFlag::eNOTIFY_TOUCH_FOUND)
    {
        data.type = vdk_physics::CollisonType::COLLISON_ENTER;
    } else if(flags & physx::PxPairFlag::eNOTIFY_TOUCH_LOST)
    {
        data.type = vdk_physics::CollisonType::COLLISON_EXIT;
    }

    data.linearVelocity = other->is<physx::PxRigidDynamic>()
                            ? other->is<physx::PxRigidDynamic>()->getLinearVelocity()
                            : physx::PxVec3(physx::PxZero);

    data.angularVelocity = other->is<physx::PxRigidDynamic>()
                             ? other->is<physx::PxRigidDynamic>()->getAngularVelocity()
                             : physx::PxVec3(physx::PxZero);

    return data;
}

vdk_physics::CollisionData
vdk_physics::PhysicsManager::generateTriggerData(physx::PxActor *object, physx::PxActor *other,
                                                 physx::PxPairFlag::Enum flag)
{
    vdk_physics::CollisionData data;

    // identificamos de que escena proviene
    data.sceneId = *static_cast<SceneId *>(object->getScene()->userData);

    // identificamos los miembros de la colision
    data.objectUid = *static_cast<uint32_t *>(object->userData);
    data.otherUid = *static_cast<uint32_t *>(other->userData);

    if(flag == physx::PxPairFlag::eNOTIFY_TOUCH_FOUND)
    {
        data.type = vdk_physics::CollisonType::TRIGGER_ENTER;
    } else if(flag == physx::PxPairFlag::eNOTIFY_TOUCH_LOST)
    {
        data.type = vdk_physics::CollisonType::TRIGGER_EXIT;
    }

    data.linearVelocity = other->is<physx::PxRigidDynamic>()
                            ? other->is<physx::PxRigidDynamic>()->getLinearVelocity()
                            : physx::PxVec3(physx::PxZero);

    data.angularVelocity = other->is<physx::PxRigidDynamic>()
                             ? other->is<physx::PxRigidDynamic>()->getAngularVelocity()
                             : physx::PxVec3(physx::PxZero);

    return data;
}

void vdk_physics::PhysicsManager::onConstraintBreak(physx::PxConstraintInfo *constraints,
                                                    physx::PxU32 count)
{
}

void vdk_physics::PhysicsManager::onWake(physx::PxActor **actors, physx::PxU32 count)
{
}

void vdk_physics::PhysicsManager::onSleep(physx::PxActor **actors, physx::PxU32 count)
{
}

void vdk_physics::PhysicsManager::onContact(const physx::PxContactPairHeader &pairHeader,
                                            const physx::PxContactPair *pairs, physx::PxU32 nbPairs)
{
    physx::PxActor *actorA = pairHeader.actors[0];
    physx::PxActor *actorB = pairHeader.actors[1];
    for(int i = 0; i < nbPairs; i++)
    {
        if((pairs[i].events & physx::PxPairFlag::eNOTIFY_TOUCH_FOUND) ||
           (pairs[i].events & physx::PxPairFlag::eNOTIFY_TOUCH_LOST))
        {

            CollisionData dataA = generateCollisonData(actorA, actorB, pairs[i].events);
            CollisionData dataB = generateCollisonData(actorB, actorA, pairs[i].events);

            collisionBuffer.push(dataA);
            collisionBuffer.push(dataB);
        }
    }
}

void vdk_physics::PhysicsManager::onTrigger(physx::PxTriggerPair *pairs, physx::PxU32 count)
{

    for(int i = 0; i < count; i++)
    {
        CollisionData dataA =
            generateTriggerData(pairs[i].triggerActor, pairs[i].otherActor, pairs[i].status);

        collisionBuffer.push(dataA);
    }
}

void vdk_physics::PhysicsManager::onAdvance(const physx::PxRigidBody *const *bodyBuffer,
                                            const physx::PxTransform *poseBuffer,
                                            const physx::PxU32 count)
{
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
