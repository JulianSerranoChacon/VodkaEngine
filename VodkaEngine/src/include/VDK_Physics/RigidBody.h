//#pragma once
//#ifndef RIGIDBODY_H
//#define RIGIDBODY_H
//
////incluir macros de exportacion/importacion
//#include "Component.h"
//#include "PxRigidBody.h"
//namespace vdk_physics {
//
//	/*VDK_API enum class BodyType {
//
//		RigidBody_DYNAMIC,
//		RigidBody_KINEMATIC,
//		RigidBody_STATIC,
//
//	};*/
//
//	class PxRigidBody;
//	class PxPhysics;
//
//	class RigidBody : public vdk_EC::Component
//	{
//	public:
//		RigidBody();
//		~RigidBody();
//		/**
//		* @brief se llama 1 sola vez al crear el rigidbody,
//		* en el instante en el que se crea (despues de todas las asignaciones de referencias)
//		*/
//		virtual void awake() override;
//
//		/**
//		* @brief se llama 1 sola vez al crear el rigidbody (despues de todos los awake)
//		*/
//		virtual void start() override;
//
//		/**
//		* @brief se llama todos los frames
//		*/
//		virtual void update() override;
//
//		/**
//		* @brief se llama todos los frames, (despues de todos los update)
//		*/
//		virtual void lateUpdate() override;
//
//		/**
//		* @brief se llama cada un intervalo fijo de tiempo FIXED_DELTA_TIME,
//		* al inicio del frame antes que update
//		*/
//		virtual void fixedUpdate() override;
//
//		/**
//		* @brief se llama cuando el rigidbody pasa a la lista de componentes
//		* que se ejecutan (las veces que ocurra)
//		*
//		* si el rigidbody se crea activo, se llama despues de el start
//		*/
//		virtual void onEnable() override;
//
//
//		/**
//		* @brief se llama cuando el rigidbody pasa a la lista de componentes
//		* que no se ejecutan (las veces que ocurra)
//		*
//		* si el rigidbody no se crea activo, NO se llama al inicio
//		* se llama antes de onDestroy , cuando se destruye el objeto
//		*/
//		virtual void onDisable() override;
//
//		/**
//		* @brief se llama cuando se destruye el rigidbody,
//		* puede ocurrir al usar remove component o cuando se destruye el objeto o escena a la que pertenecen
//		*
//		* se llama despues de onDisable en la llamada a Destroy
//		*/
//		virtual void onDestroy() override;
//
//		void setPxPhysics(physx::PxPhysics* px);
//		physx::PxRigidBody* getRigidBody();
//
//	private:
//		physx::PxRigidBody* rigidBody;
//		physx::PxPhysics* Px;
//		//BodyType bodyType;
//
//		//float mass;
//		
//
//	};
//}
//#endif // !RIGIDBODY_H