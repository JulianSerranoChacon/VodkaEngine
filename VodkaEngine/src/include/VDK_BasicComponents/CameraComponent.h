#pragma once

#ifndef CAMERA_WRAPPER_H
#define CAMERA_WRAPPER_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/Component.h"

namespace Ogre
{
class Camera;
class Viewport;
class SceneNode;
class Entity;
}

namespace vdk_EC
{

}

namespace vdk_basic_components
{

/**
 * @brief Componente que añade la cámara hacia adonde apunta el gameObject al que esta asignado..
 */
VDK_API class CameraComponent : public vdk_EC::Component
{
public:
    void start() override;

    void update() override;

    //void onEnable() override;

    //void onDisable() override;

    void onDestroy() override;

    void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;

private:
    Ogre::Camera *_cam = nullptr;
    Ogre::SceneNode *_camSceneNode = nullptr;
    Ogre::Viewport *_viewport = nullptr;
};

}

#endif