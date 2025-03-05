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

#include <extensions/PxDefaultAllocator.h>
#include <extensions/PxDefaultErrorCallback.h>
#include <extensions/PxDefaultCpuDispatcher.h>

#include <foundation/PxFoundation.h>
#include <foundation/PxTransform.h>
#include <foundation/PxPhysicsVersion.h>

#include <common/PxTolerancesScale.h>
#include <pvd/PxPvdTransport.h>

#include <PxPhysics.h>
#include <PxSceneDesc.h>
#include <PxScene.h>
#include <pvd/PxPvd.h>

namespace vdk_physics
{

VDK_API class PhysicsManager
{

public:
    VDK_API PhysicsManager();
    //@brief Inicializa la escena de fisicas de PhysX
    VDK_API void initPhysics();
    

    //@brief Actualiza la escena de fisicas
    VDK_API void updatePhyscis(bool interactive, double t);

    //@brief Destructor de RenderManager
    VDK_API ~PhysicsManager();

    //@brief Libera los recursos de PhysX
    VDK_API void cleanupPhysics(bool interactive);

private:

    physx::PxDefaultCpuDispatcher *gDispatcher;

    physx::PxFoundation *gFoundation;
    physx::PxPhysics *gPhysics;


    physx::PxMaterial *gMaterial;

    physx::PxPvd *gPvd;

    physx::PxScene *gScene;
    //ContactReportCallback gContactReportCallback;

    physx::PxTransform *x, *y, *z, *origin;
    
};
} // namespace vdk_physics


#endif