#pragma once
#ifndef RIGIDBODY_H
#define RIGIDBODY_H

//incluir macros de exportacion/importacion
#include "PxRigidBody.h"
#include "../VDK_EC/Component.h"
#include <vector>

namespace vdk_physics {

	VDK_API enum class BodyType {
		DYNAMIC,
		KINEMATIC,
		STATIC
	};

	class PxRigidActor;
	class PxRigidDynamic;
	class PxRigidStatic;
	class PxPhysics;
	class PxScene;
	class PxMaterial;

	class RigidBody : public vdk_EC::Component
	{
	public:
		RigidBody();
		~RigidBody();

		void createRigidBody(BodyType type, physx::PxScene* scene, physx::PxPhysics* physics, physx::PxMaterial* material, std::vector<float> pos, std::vector<float> geoB, float mass);

		void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const& map) override {};

		/**
		* @brief se llama 1 sola vez al crear el rigidbody,
		* en el instante en el que se crea (despues de todas las asignaciones de referencias)
		*/
		virtual void awake() override;

		/**
		* @brief se llama 1 sola vez al crear el rigidbody (despues de todos los awake)
		*/
		virtual void start() override;

		/**
		* @brief se llama todos los frames
		*/
		virtual void update() override;

		/**
		* @brief se llama todos los frames, (despues de todos los update)
		*/
		virtual void lateUpdate() override;

		/**
		* @brief se llama cada un intervalo fijo de tiempo FIXED_DELTA_TIME,
		* al inicio del frame antes que update
		*/
		virtual void fixedUpdate() override;

		/**
		* @brief se llama cuando el rigidbody pasa a la lista de componentes
		* que se ejecutan (las veces que ocurra)
		*
		* si el rigidbody se crea activo, se llama despues de el start
		*/
		virtual void onEnable() override;


		/**
		* @brief se llama cuando el rigidbody pasa a la lista de componentes
		* que no se ejecutan (las veces que ocurra)
		*
		* si el rigidbody no se crea activo, NO se llama al inicio
		* se llama antes de onDestroy , cuando se destruye el objeto
		*/
		virtual void onDisable() override;

		/**
		* @brief se llama cuando se destruye el rigidbody,
		* puede ocurrir al usar remove component o cuando se destruye el objeto o escena a la que pertenecen
		*
		* se llama despues de onDisable en la llamada a Destroy
		*/
		virtual void onDestroy() override;

		void setPxPhysics(physx::PxPhysics* px);

		/**
		* @brief metodos para manipular el rigidbody, basandose en la clase de Unity, he escogido los basicos
		* Para consultar mas metodos del rigidBody y demas de Unity, ir al enlace:
		* https://docs.unity3d.com/es/2019.4/ScriptReference/Rigidbody.html
		*/


		/**
		* @brief se llama cuando se quiere aplicar una fuerza en una direccion
		*/
		void addForce(float fX, float fY, float fZ); //Cambiar floats por un vector de tipo float

		/**
		* @brief se llama cuando se quiere aplicar un esfuerzo de torsion al rigidBody en un eje
		*/
		void addTorque() {};

		/**
		* @brief se llama cuando se quiere que el rigidBody se mueva en una direccion
		*/
		void movePosition(float fX, float fY, float fZ); //Cambiar floats por un vector de tipo float

		/**
		* @brief se llama cuando se quiere que el rigidBody se rote en una direccion
		*/
		void moveRotation(float fX, float fY, float fZ); //Cambiar floats por un vector de tipo float

		physx::PxRigidDynamic* getDynamic();

	private:
		physx::PxRigidActor* rigidBody;
		physx::PxRigidDynamic* rigidBodyDynamic;
		physx::PxRigidStatic* rigidBodyStatic;
		physx::PxPhysics* mPx;
		physx::PxScene* mScene;
		physx::PxMaterial* mMaterial;
		BodyType bodyType;

		float mass;


	};
}
#endif // !RIGIDBODY_H