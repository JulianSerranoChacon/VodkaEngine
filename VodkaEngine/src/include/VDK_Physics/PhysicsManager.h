#pragma once

#ifndef PHYSICS_MANAGER_H
#define PHYSICS_MANAGER_H

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar
#include <PxQueryFiltering.h>
#include <queue>
#include <string>
#include <unordered_map>
#include <optional>

#include <PxSimulationEventCallback.h>

#include "Katernion.h"
#include "PhysicDefs.h"

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

namespace physx
{
class PxDefaultCpuDispatcher;
class PxFoundation;
class PxPhysics;
class PxMaterial;
class PxRigidDynamic;
class PxRigidBody;
class PxShape;

class PxPvd;
class PxScene;
// class ContactReportCallback;
} // namespace physx

namespace vdk_core
{
class EngineCore;
}

/** \addtogroup Fisica
*  @{hola creo que aqui va la descripcion
*/


namespace vdk_physics
{
/**
 * @brief Callback de un filtro custom para gestionar las capas de fisica en los raycasts 
 */
class CustomRaycastFilter : public physx::PxQueryFilterCallback
{
public:
    physx::PxQueryHitType::Enum preFilter(const physx::PxFilterData& filterData, const physx::PxShape* shape,
                                          const physx::PxRigidActor* actor, physx::PxHitFlags& queryFlags) override;
    physx::PxQueryHitType::Enum postFilter(const physx::PxFilterData& filterData, const physx::PxQueryHit& hit,
        const physx::PxShape* shape, const physx::PxRigidActor* actor) override;
};
/**
 * @brief Engargado de gestionar y ofrecer los servicios que esten relacionados con la fisica como son:
 * 
 * - La creacion y destruccion de RigidBodys
 * 
 * - Las scene queries(raycast y overlaps)
 * 
 * - La detecccion de colisiones durante la simulacion fisica
 * 
 */
VDK_API class PhysicsManager : physx::PxSimulationEventCallback
{

public:
    using SceneId = std::optional<std::string>;

    /**
     * @brief Devuelve la instancia del singleton, si no hay, devuelve nullptr
     * @return Instancia de singeltone, si no hay, devuelve nullptr
     */
    VDK_API static vdk_physics::PhysicsManager *getInstance();

    /**
     * @brief inicializa la instancia y los recursos que necesite el singleton
     */
    VDK_API static void init();

    /**
     * @brief destruye la instancia y libera los recursos que se hayan usado
     */
    VDK_API static void close();

    //@brief configura la matriz de colisiones en base al archivo indicado en la ruta que recibe el metodo
    VDK_API void configCollisionLayers(const std::string& path);

    //@brief Actualiza la escena o escenas de fisicas
    VDK_API void UpdatePhysics(bool interactive, double t);

    //@brief Libera los recursos de PhysX
    VDK_API void cleanupPhysics(bool interactive);

    /**
     * @brief Crea una escena fisica donde correr la simulacion
     */
    VDK_API void createPhysicScene(const SceneId &id);

    /**
     * @brief Libera una escena física eliminando sus elementos
     * @param id idnetificador de la escena (se establecera mas adelante que tipo usar)
     */
    VDK_API void freePhysicScene(const SceneId &id);

    /**
     * @brief Crea un rigidbody dinamico en la escena inicada
     * @param id identificador de la escena
     * @param pos Posicion inicial del rigidbody
     * @param rot Rotacion inicial del rigidbody
     * @return
     */
    VDK_API physx::PxRigidActor *createDinamicRigidbody(const SceneId &id);

    /**
     * @brief Crea un rigidbody estatico en la escena inicada
     * @param id identificador de la escena
     * @param pos Posicion del rigidbody
     * @param rot Rotacion del rigidbody
     * @return
     */
    VDK_API physx::PxRigidActor *createStaticRigidbody(const SceneId &id);

    /**
     * @brief Cambia un Dynamic rigid body a un Static rigid body
     * @param actor Rigidbody a cambiar
     */
    VDK_API void setStaticBody(physx::PxRigidActor * &actor) const;

    /**
     * @brief Cambia un Static rigid body a un Dynamic rigid body
     * @param actor Rigidbody a cambiar
     */
    VDK_API void setDynamicBody(physx::PxRigidActor *&actor) const;

    VDK_API physx::PxShape *createShape(const ShapeData &data,
                                        const MaterialData &material = MaterialData(), int collisionLayer = 0);

    VDK_API void scaleShape(physx::PxShape &shape, vdk_Utils::Vektor3 scale);

    /**
     * @brief Lanza un Raycast en la escena especificada, devuelve true si se produce un hit y false en el caso contrario
     * @param sceneId Id de la escena en la que se quiere lanzar el Raycast
     * @param origin Punto de origen del Raycast
     * @param direction Vector de direccion del Raycast
     * @param distance Distancia maxima del Raycast
     * @param hit Datos de salida del hit del Raycast
     * @param layer Indice de la capa de la matriz de colisiones cuya mascara de capa usara el raycast, si no se especifica el raycasta fectara a todas las capas
     */
    VDK_API bool raycast(const SceneId& sceneId, const vdk_Utils::Vektor3& origin, const vdk_Utils::Vektor3& direction, float distance, RaycastHitData* hit = nullptr, int layer = -1);

    VDK_API inline uint32_t getLayerMask(int maskNumber) { return _collisionLayersMatrix[maskNumber]; }

    VDK_API void setActivePhysicScene(const SceneId& id, bool active);

    /**
     * @brief Agrega un actor fisico a una escena
     * 
     * @remark Este metodo es usado por componentes Fisicos del motor
     * 
     * @param id 
     * @param actor 
     * @return 
     */
    VDK_API void addActorToScene(const SceneId& id, physx::PxActor& actor);

private:
    PhysicsManager() = default;
    ~PhysicsManager() = default;


    /**
     * @brief inicializa los recursos que necesite el singleton
     */
    VDK_API void initPriv();

    /**
     * @brief genera los datos de la colison que seran procesados
     * @param object objeto base
     * @param other objetos con el que se colisona
     * @param flags flags para saber que tipo de colision es
     * @return
     */
    CollisionData generateCollisonData(physx::PxActor *object, physx::PxActor *other,
                                       physx::PxPairFlags flags);

    /**
     * @brief genera los datos de la colison del trigger que seran procesados
     * @param trigger objeto que contiene el trigger
     * @param other objeto que interactura con el trigger
     * @param flag flag para saber si es enter o exit
     * @return
     */
    CollisionData generateTriggerData(physx::PxActor *trigger, physx::PxActor *other,
                                      physx::PxPairFlag::Enum flag);

    // Heredado vía PxSimulationEventCallback
    void onConstraintBreak(physx::PxConstraintInfo *constraints, physx::PxU32 count) override;

    void onWake(physx::PxActor **actors, physx::PxU32 count) override;

    void onSleep(physx::PxActor **actors, physx::PxU32 count) override;

    void onContact(const physx::PxContactPairHeader &pairHeader, const physx::PxContactPair *pairs,
                   physx::PxU32 nbPairs) override;

    void onTrigger(physx::PxTriggerPair *pairs, physx::PxU32 count) override;

    void onAdvance(const physx::PxRigidBody *const *bodyBuffer,
                   const physx::PxTransform *poseBuffer, const physx::PxU32 count) override;

    static PhysicsManager *_instance;

    physx::PxFoundation *_foundation = nullptr;
    physx::PxPhysics *_physics = nullptr;
    std::unordered_map<SceneId, std::pair<physx::PxScene *,bool>> _scenes;
    physx::PxDefaultCpuDispatcher *_dispatcher = nullptr;

    std::queue<CollisionData> collisionBuffer;

    //Matriz de las capas de colision de dimension 32x32
    std::vector<uint32_t> _collisionLayersMatrix;

    friend vdk_core::EngineCore;

    //Filtro custom que usan los raycasts para las capas de colisiones
    CustomRaycastFilter _raycastFilter;

};

inline physx::PxVec3 toPxVec(const vdk_Utils::Vektor3& vec)
{
    return physx::PxVec3(vec.getX(), vec.getY(), vec.getZ());
}

inline physx::PxQuat toPxQuat(const vdk_Utils::Katernion& quat) {
    return   physx::PxQuat(quat.getX(), quat.getY(), quat.getZ(), quat.getW());
}

inline vdk_Utils::Vektor3 toVektor(const physx::PxVec3& vec)
{
    return vdk_Utils::Vektor3(vec.x, vec.y, vec.z);
}

inline vdk_Utils::Katernion toKaternion(const physx::PxQuat& quat) {
    return vdk_Utils::Katernion(quat.w, quat.x, quat.y, quat.z);
}

} // namespace vdk_physics

#endif