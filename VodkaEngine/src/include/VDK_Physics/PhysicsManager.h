#pragma once

#ifndef PHYSICS_MANAGER_H
#define PHYSICS_MANAGER_H

#ifndef PX_FOUNDATION_VERSION_NUMBER_H
#define PX_FOUNDATION_VERSION_NUMBER_H


#define PX_FOUNDATION_VERSION_MAJOR 1
#define PX_FOUNDATION_VERSION_MINOR 0
#define PX_FOUNDATION_VERSION_BUGFIX 0
#endif
#define PX_FOUNDATION_VERSION                                                                                          \
	((PX_FOUNDATION_VERSION_MAJOR << 24) + (PX_FOUNDATION_VERSION_MINOR << 16) + (PX_FOUNDATION_VERSION_BUGFIX << 8) + 0)

#define PVD_HOST "127.0.0.1"


// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif


namespace physx {
    class PxDefaultCpuDispatcher;
    class PxFoundation;
    class PxPhysics;
    class PxMaterial;

    class PxPvd;
    class PxScene;
    //class ContactReportCallback;
}
namespace vdk_physics
{

VDK_API class PhysicsManager
{

public:
    VDK_API PhysicsManager();
    //@brief Inicializa la escena o escenas de fisicas de PhysX
    VDK_API void initPhysics();
    

    //@brief Actualiza la escena o escenas de fisicas
    VDK_API void updatePhyscis(bool interactive, double t);

    //@brief Destructor de PhysicsManager
    VDK_API ~PhysicsManager();

    //@brief Libera los recursos de PhysX
    VDK_API void cleanupPhysics(bool interactive);

private:


    physx::PxFoundation *gFoundation;
    physx::PxPhysics *gPhysics;
    physx::PxMaterial *gMaterial;

    physx::PxScene *gScene; //Escena de fisicas
    physx::PxDefaultCpuDispatcher *gDispatcher;
    //physx::ContactReportCallback* gContactReportCallback;

       
};
} // namespace vdk_physics


#endif