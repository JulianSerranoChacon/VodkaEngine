#pragma once

#ifndef PHYSICS_MANAGER_H
#define PHYSICS_MANAGER_H

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar
#include <PxSimulationEventCallback.h>
#include <string>
#include <unordered_map>
#include <vector>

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

namespace vdk_physics
{
VDK_API enum class RigidBodyType { DYNAMIC, KINEMATIC, STATIC };

/**
 * @brief Clasificacion de las formas de la mallas de colision
 */
VDK_API enum class ShapeType { 
    /**
     * @brief Forma de caja
     */
    BOX,
    /**
     * @brief Forma de esfera
     */
    SPHERE, 
    /**
     * @brief Forma de capsula
     */
    CAPSULE };

/**
 * @brief 
 */
VDK_API class PhysicsManager
{

public:
    using SceneId = std::string;

    /**
     * @brief Datos para crear las mallas de colison
     * 
     * Se debe tratar como una union
     */
    struct ShapeData
    {
        /**
         * @brief Tipo de la figura a describir
         */
        ShapeType type = ShapeType::BOX;

        union
        {
            /**
             * @brief Se describe con las distancias del centro de la caja hasta cada uno de los
             * extremos (hx,hy,hz)
             */
            struct
            {
                float hx = 1;
                float hy = 1;
                float hz = 1;
            } box;

            /**
             * @brief Se describe con el radio de la esfera correspondiente
             */
            struct
            {
                float radious = 1;
            } sphere;

            /**
             * @brief Se describe con un radio (de las esferas) y
             * la mitad de la distnacia los centros de las esferas
             */
            struct
            {
                float radious = 1;
                float halfHeight = 1;
            } capsule;
        };

        ShapeData() {}
    };

    /**
     * @brief Datos para la creacion de materiales fisicos
     */
    struct MaterialData
    {
        float staticFriction = 1.f;
        float dynamicFriction = 1.f;
        float restitution = 1.f;
    };

    /**
     * @brief Devuelve la instancia del singleton, si no hay, devuelve nullptr
     * @return Instancia de singeltone, si no hay, devuelve nullptr
     */
    static PhysicsManager *getInstance();

    /**
     * @brief inicializa la instancia y los recursos que necesite el singleton
     */
    static void init();

    /**
     * @brief destruye la instancia y libera los recursos que se hayan usado
     */
    static void close();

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
    VDK_API void createPhysicScene(const SceneId& id);

    /**
     * @brief Libera una escena física eliminando sus elementos
     * @param id idnetificador de la escena (se establecera mas adelante que tipo usar)
     */
    VDK_API void freePhysicScene(const SceneId& id);

    /**
     * @brief Crea un rigidbody dinamico segun los datos inidcados
     * no aniade nada a la escena y pone el rigidbody en la posicon (0,0,0)
     * @param data
     * @return Rigidbody
     */
    VDK_API physx::PxRigidActor *createDinamicRigidbody(const ShapeData &data = ShapeData());

    /**
     * @brief Crea un rigidbody dinamico segun los datos inidcados
     * no aniade nada a la escena y pone el rigidbody en la posicon (0,0,0)
     * @param data
     * @return Rigidbody
     */
    VDK_API physx::PxRigidActor *createStaticRigidbody(const ShapeData &data = ShapeData());

    /**
     * @brief Cambia un Dynamic rigid body a un Static rigid body
     * @param actor Rigidbody a cambiar
     */
    VDK_API void setStaticBody(physx::PxRigidActor *actor) const;


    /**
     * @brief Cambia un Static rigid body a un Dynamic rigid body
     * @param actor Rigidbody a cambiar 
     */
    VDK_API void setDynamicBody(physx::PxRigidActor *actor) const;

private:
    PhysicsManager() = default;

    ~PhysicsManager() = default;

    VDK_API physx::PxShape *createShape(const ShapeData &data, const MaterialData& material = MaterialData());

    static PhysicsManager *_instance;

    physx::PxFoundation *_foundation = nullptr;
    physx::PxPhysics *_physics = nullptr;
    std::unordered_map<SceneId, physx::PxScene *> _scenes;
    physx::PxDefaultCpuDispatcher *_dispatcher = nullptr;

    // physx::ContactReportCallback* gContactReportCallback;
};
} // namespace vdk_physics

#endif