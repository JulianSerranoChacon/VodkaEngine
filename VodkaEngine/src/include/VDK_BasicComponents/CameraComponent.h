#pragma once

#ifndef CAMERA_WRAPPER_H
#define CAMERA_WRAPPER_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "VDK_EC/Component.h"
//#include "VDK_Utils/checkML.h"

namespace Ogre
{
class Camera;
class Viewport;
class SceneNode;
class Entity;
}

namespace vdk_EC
{
class Transform;
}

namespace vdk_Utils
{
class Vektor3;
}

namespace vdk_basic_components
{

/**
 * @brief Componente que añade la cámara a la posición del gameObject que esta asignado, va con transform.
 * Puedes cambiar la dirección de apuntado con lookAt.
 /* PLANTILLA CAMERA_COMPONENT
    className = "class vdk_basic_components::CameraComponent",
    isEnable = true,
    id = 1,
    initializationVariables = {
        { name = "nearClipDistance", value = 5, type0="int"},
        { name = "farClipDistance", value = 999999, type0="int"},
        { name = "fov", value = 90, type0="int"}
    }
 */
VDK_API class CameraComponent : public vdk_EC::Component
{
public:
    //TODO: implementar constructor por copia, se usa en el instantiate, asi que debe
    //ser una copia profunda generando un nuevo objeto en el motor de tecnologia correspondiente si es necesario
    //CameraComponent(const CameraComponent& other) = default;

    virtual Component* clone() const override {
        return new CameraComponent(*this);
    }

    //TODO: implementar onSceneChange, al igual que en el constructor por copia, se debe tener en cuenta 
    //la gestion en la escena de los motores de tecnologia y si es necesario hacer una copia profunda y destruir la instancia original
    //void onSceneChange(const vdk_EC::Scene* scene) override;


    //@brief Cambia la amplitud de la cámara
    //@param newFov el nuevo valor en grados
    VDK_API void changeFov(int newFov);
    
    //@brief alterna entre ocultar el mouse y bloquearlo en mtiad de pantalla y liberarlo
    //@return devuelve si esta bloqueado o no
    VDK_API bool toggleLockMouse();

    void awake() override;

    void start() override;

    //@brief Actualiza la posición de la cámara para que sea la misma que la del transform
    void update() override;

    //void onEnable() override;

    //void onDisable() override;


    void onDestroy() override;

    void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;

 

private:
    vdk_EC::Transform *_transform;

    Ogre::Camera *_cam = nullptr;
    Ogre::SceneNode *_camSceneNode = nullptr;
    Ogre::Viewport *_viewport = nullptr;
};

}

#endif