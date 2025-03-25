#pragma once

#ifndef CAMERA_WRAPPER_H
#define CAMERA_WRAPPER_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

namespace Ogre
{
class Camera;
class SceneNode;
}

namespace vdk_EC
{
class Component;
}

namespace vdk_render
{

VDK_API class CameraComponent { /*vdk_EC::Component
{
public:
    VDK_API CameraComponent();

    VDK_API ~CameraComponent();

    virtual void update override();

private:
    Ogre::Camera *_cam = nullptr;
    Ogre::SceneNode *_camSceneNode = nullptr;*/
};

}

#endif