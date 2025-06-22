#pragma once

#include "VDK_Utils/Vektor.h"

namespace vdk_EC
{
	class GameObject;
	class Transform;
}

namespace vdk_physics {
	class RigidBody;
	/**
	 * @brief Datos que recibiran los componentes cuando su collider colisione con otro
	 */
	struct Collision
	{
		//Este struct se puede mover a otro sistio si es necesario auque teniendo en cuenta que necesita de tener componetes aqui deberia estar bien

		/**
		 * @brief
		 */
		vdk_EC::GameObject* other = nullptr;
		vdk_EC::Transform* transform = nullptr;
		vdk_physics::RigidBody* rigidBody = nullptr;
		vdk_Utils::Vektor3 linearVelocity;
		vdk_Utils::Vektor3 angularVelocity;
	};


}