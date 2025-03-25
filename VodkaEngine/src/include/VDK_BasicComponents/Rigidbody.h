#pragma once
#ifndef RIGIDBODY_H
#define RIGIDBODY_H

// incluir macros de exportacion/importacion
#include "../VDK_EC/Component.h"
#include "PxRigidBody.h"
#include <vector>
#include <foundation/PxVec3.h>

namespace physx {
    class PxRigidActor;
    class PxRigidDynamic;
    class PxRigidStatic;
    class PxPhysics;
    class PxScene;
    class PxMaterial;
}

namespace vdk_physics
{


enum class RigidBodyType;

class RigidBody : public vdk_EC::Component
{
public:
    RigidBody();
    ~RigidBody();

    void createRigidBody(RigidBodyType type, physx::PxScene* scene, physx::PxPhysics* physics,
    physx::PxMaterial* material, std::vector<float> pos, std::vector<float> geoB, float mass);

    void initSerializedFields(
        std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override
    {
    }

    /**
     * @brief metodos para manipular el rigidbody, basandose en la clase de Unity, he escogido los
     * basicos Para consultar mas metodos del rigidBody y demas de Unity, ir al enlace:
     * https://docs.unity3d.com/es/2019.4/ScriptReference/Rigidbody.html
     */

    /**
     * @brief se llama cuando se quiere aplicar una fuerza en una direccion
     */
    void addForce(float fX, float fY, float fZ); // Cambiar floats por un vector de tipo float

    /**
     * @brief se llama cuando se quiere aplicar un esfuerzo de torsion al rigidBody en un eje
     */
    void addTorque() {};

    /**
     * @brief se llama cuando se quiere que el rigidBody se mueva en una direccion
     */
    void setVelocity(float fX, float fY, float fZ); // Cambiar floats por un vector de tipo float

    /**
     * @brief se llama cuando se quiere que el rigidBody se rote en una direccion
     */
    void setAngularVelocity(float fX, float fY,
                            float fZ); // Cambiar floats por un vector de tipo float
    
    /**
     * @brief se llama cuando se quiere cambiar la masa del rigidBody
     */
    void setMass(float mass);

    /**
     * @brief cambia el material del rigidBody, después es necesario volver a crear el rigidBody para aplicar los cambios
     */
    void setMaterial(physx::PxMaterial* material);

    /**
     * @brief cambia el tipo de cuerpo del rigidBody, después es necesario volver a crear el rigidBody para aplicar los cambios
     */
    void setBodyType(RigidBodyType type);

    /**
     * @brief devuelve la velocidad lineal del rigidBody en un vector
     */
    physx::PxVec3 getVelocity();
    
    /**
     * @brief devuelve la velocidad angular del rigidBody en un vector
     */
    physx::PxVec3 getAngularVelocity();

    /**
     * @brief devuelve la masa del rigidBody
     */
    float getMass();

    RigidBodyType getBodyType();

    physx::PxRigidActor *getActor();

private:
    physx::PxRigidActor* mActor;
    /*physx::PxRigidDynamic *rigidBodyDynamic;
    physx::PxRigidStatic *rigidBodyStatic;*/
    physx::PxMaterial *mMaterial;
    RigidBodyType bodyType;
};

} // namespace vdk_physics
#endif // !RIGIDBODY_H