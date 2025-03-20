#pragma once

#ifndef PHYSICS_MANAGER_H
#define PHYSICS_MANAGER_H

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar
#include <vector>
#include <PxSimulationEventCallback.h>

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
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

namespace vdk_physics
{
VDK_API enum class BodyType { DYNAMIC, KINEMATIC, STATIC };

VDK_API enum class ShapeType {BOX,SPHERE,CAPSULE};

VDK_API class PhysicsManager :public physx::PxSimulationEventCallback
{

public:
    struct ShapeData
    {
        ShapeType type = ShapeType::BOX;

        union
        {
            struct
            {
                float hx = 1;
                float hy = 1;
                float hz = 1;
            } box;

            struct
            {
                float radious = 1;
            } sphere;

            struct
            {
                float radious = 1;
                float halfHeight = 1;
            } capsule;
        };

        ShapeData() {
        }
    };

    VDK_API PhysicsManager();
    //@brief Inicializa la escena o escenas de fisicas de PhysX
    VDK_API void initPhysics();

    //@brief Actualiza la escena o escenas de fisicas
    VDK_API void updatePhyscis(bool interactive, double t);

    //@brief Destructor de PhysicsManager
    VDK_API ~PhysicsManager();

    //@brief Libera los recursos de PhysX
    VDK_API void cleanupPhysics(bool interactive);

    /**
     * @brief Crea una escena fisica donde correr la simulacion 
     */
    VDK_API void createPhysicScene(/*vdkvector*/);

    /**
     * @brief Libera una escena física eliminando sus elementos
     * @param id idnetificador de la escena (se establecera mas adelante que tipo usar)
     */
    VDK_API void freePhysicScene(int id);

    /**
     * @brief Crea un rigidbody segun los datos inidcados 
     * no aniade nada a la escena y pone el rigidbody en la posicon (0,0,0)
     * @param data 
     * @return Rigidbody 
     */
    VDK_API physx::PxRigidBody *createRigidbody(const ShapeData& data);


    /*VDK_API RigidBody* createRigidBodyDynamic(std::vector<float> pos, std::vector<float> geoB,
    float mass); VDK_API RigidBody* createRigidBodyStatic(std::vector<float> pos, std::vector<float>
    geoB);*/
    

private:
    VDK_API physx::PxShape *createShape(const ShapeData& data);

    physx::PxFoundation *gFoundation;
    physx::PxPhysics *gPhysics;
    physx::PxScene *gScene; // Escena de fisicas
    physx::PxDefaultCpuDispatcher *gDispatcher;
    physx::PxMaterial *gMaterial;

    void onConstraintBreak(physx::PxConstraintInfo* constraints, physx::PxU32 count) override {};

    void onWake(physx::PxActor** actors, physx::PxU32 count) override {};

    void onSleep(physx::PxActor** actors, physx::PxU32 count) override {};

    void onContact(const physx::PxContactPairHeader &pairHeader, const physx::PxContactPair *pairs,
                   physx::PxU32 nbPairs) override;
    void onTrigger(physx::PxTriggerPair *pairs, physx::PxU32 count) override;

    void onAdvance(const physx::PxRigidBody* const* bodyBuffer, const physx::PxTransform* poseBuffer, const physx::PxU32 count) override {};
    // physx::ContactReportCallback* gContactReportCallback;
};
} // namespace vdk_physics

#endif