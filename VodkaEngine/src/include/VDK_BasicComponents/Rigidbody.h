#pragma once
#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/Component.h"
#include "VDK_Physics/PhysicDefs.h"
#include "VDK_Utils/Vektor.h"


/** \addtogroup Fisica
*  @{
*/

namespace vdk_Utils {
    class Vektor3;
}

namespace physx {
    class PxRigidActor;
    class PxPhysics;
    class PxScene;
}

namespace vdk_physics
{

enum class RigidBodyType;

/**
 * @brief Encargado de manipular el PxRigidActor del Collider
 *
 *
 * Ejemplo formato para LUA:
 *
 * ``` LUA
 * className = "class vdk_physics::RigidBody",
 * isEnable = true,
 * id = ---,
 * initializationVariables = {
 *      float = {name = "mass", value = 20.0, type0 = "float"},
 *      int = {name = "myBodyType", value = 0, type0 = "int"}, --0 es Dinamico, cualquier otro valor es Estatico
 *      canUseDamping = {name = "useDamping", value = true, type0 = "bool"},
 *      damping = {name = "damping", value = 0.05, type0 = "float"} --Valores no muy altos son aconsejados o la velocidad se corta abruptamente al usar addForce
 * }
 * ```
 *
 **/
VDK_API class RigidBody : public vdk_EC::Component
{
public:
    //TODO: implementar constructor por copia, se usa en el instantiate, asi que debe
    //ser una copia profunda generando un nuevo objeto en el motor de tecnologia correspondiente si es necesario
    RigidBody(const RigidBody& other) = default;

    virtual Component* clone() const override {
        return new RigidBody(*this);
    }

    //TODO: implementar onSceneChange, al igual que en el constructor por copia, se debe tener en cuenta 
    //la gestion en la escena de los motores de tecnologia y si es necesario hacer una copia profunda y destruir la instancia original
    //void onSceneChange(const vdk_EC::Scene* scene) override;


    RigidBody();
    ~RigidBody();

    void awake() override;

    void start() override;

    void update() override;

    void onSceneChange(const vdk_EC::Scene* newScene) override;

    /**
     * @brief Crea un RigidBody para el GameObject, si este ya tiene un Collider.
     * Concretamente coge el PXRigidActor del Collider como referencia y hace las modificaciones necesarias.
     * @param type Tipo de cuerpo que sera el RigidBody, si es DYNAMIC o STATIC
     * @param mass Valor de la masa que será aplicado si el RigidBody va a ser DYNAMIC
     * @param useDamping Valor que determinara si aplicar o no el damping, cuando el RigidBody vaya a ser DYNAMIC
     * @param dampingD Valor del damping que será aplicado si el RigidBody va a ser DYNAMIC para controlar mejor la velocidad a gusto
     */
    void createRigidBody(RigidBodyType type, float mass, bool useDamping, float dampingD);

    void initSerializedFields(
        std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override;

    /**
     * @brief metodos para manipular el rigidbody, basandose en la clase de Unity, he escogido los
     * basicos Para consultar mas metodos del rigidBody y demas de Unity, ir al enlace:
     * https://docs.unity3d.com/es/2019.4/ScriptReference/Rigidbody.html
     */

    /**
     * @brief se llama cuando se quiere aplicar una fuerza en una direccion
     * si se quiere hacer constante la fuerza, hay que llamar al metodo en todo momento
     */
    VDK_API void addForce(vdk_Utils::Vektor3 force); // Cambiar floats por un vector de tipo float

    /**
     * @brief se llama cuando se quiere aplicar un esfuerzo de torsion al rigidBody en un eje
     */
    VDK_API void addTorque(vdk_Utils::Vektor3 torque);

    /**
     * @brief se llama cuando se quiere que el rigidBody se mueva en una direccion
     * si se quiere hacer constante la velocidad, hay que llamar al metodo en todo momento
     */
    VDK_API void setVelocity(vdk_Utils::Vektor3 velocity); // Cambiar floats por un vector de tipo float

    /**
     * @brief se llama cuando se quiere que el rigidBody se rote en una direccion
     */
    VDK_API void setAngularVelocity(vdk_Utils::Vektor3 angVel); // Cambiar floats por un vector de tipo float
    
    /**
     * @brief se llama cuando se quiere cambiar la masa del rigidBody
     */
    VDK_API void setMass(float mass);

    /**
     * @brief cambia el tipo de cuerpo del rigidBody, después es necesario volver a crear el rigidBody para aplicar los cambios
     */
    VDK_API void setBodyType(RigidBodyType type);

    /**
     * @brief se encarga de restringir o no la rotacion en un eje especifico
     * @param freeze, true = se BLOQUEA el eje correspondiente; false = se DESBLOQUEA el eje correspondiente
     * @param axes, eje que se quiere bloquear
     */
    VDK_API void freezeRotation(bool freeze, vdk_physics::PhysicAxes axes);

    /**
     * @brief se encarga de restringir o no el movimiento en un eje especifico
     * @param freeze, true = se BLOQUEA el eje correspondiente; false = se DESBLOQUEA el eje correspondiente
     * @param axes, eje que se quiere bloquear
     */
    VDK_API void freezeMovement(bool freeze, vdk_physics::PhysicAxes axes);

    /**
     * @brief devuelve la velocidad lineal del rigidBody en un vector
     */
    VDK_API vdk_Utils::Vektor3 getVelocity();
    
    /**
     * @brief devuelve la velocidad angular del rigidBody en un vector
     */
    VDK_API vdk_Utils::Vektor3 getAngularVelocity();

    /**
     * @brief devuelve la masa del rigidBody
     */
    VDK_API float getMass();

    VDK_API RigidBodyType getBodyType();

    VDK_API physx::PxRigidActor *getActor();
    
    void onDestroy() override;

private:

    physx::PxRigidActor * _mActor;
    RigidBodyType _bodyType;

    float mass;
    float damping;
    bool useDamping;

};

} // namespace vdk_physics
#endif // !RIGIDBODY_H