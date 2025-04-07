#include "PhysicsMain.h" 
#include "PxPhysicsAPI.h" //nonononononono jamas hacer esto, ilegal, esta prohibidisimo, solo estoy haciendo pruebas
#include "extensions/PxDefaultAllocator.h"
#include "extensions/PxDefaultErrorCallback.h"
#include <iostream>


namespace vdk_physics {


	void helloPhysics() {
		std::cout << "Hello from physics module!!!" << '\n';

	        static physx::PxDefaultErrorCallback gDefaultErrorCallback;
                static physx::PxDefaultAllocator gDefaultAllocatorCallback;

                physx::PxFoundation* mFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, gDefaultAllocatorCallback,
                    gDefaultErrorCallback);
               /*if(!mFoundation)
                    fatalError("PxCreateFoundation failed!");*/
	}



}
