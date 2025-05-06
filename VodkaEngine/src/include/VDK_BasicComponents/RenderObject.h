#pragma once

#ifndef RENDER_OBJECT_H
#define RENDER_OBJECT_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include <string>
#include <unordered_map>
#include "VDK_EC/Component.h"
//#include "VDK_Utils/checkML.h"

namespace Ogre
{
class SceneNode;
class Entity;
class AnimationState;
} // namespace Ogre



namespace vdk_render
{
class RenderManager;
}

namespace vdk_EC
{
class Transform;
}

namespace vdk_Utils
{
class Vektor3;
class Katernion;
}

namespace vdk_basic_components{
    /**
 * @struct Keyframe
 * @brief Keyframe para poder crear animaciones con keyframe.
 */
VDK_API struct Keyframe
{
    float time; /**< Tiempo en segundos del keyframe*/
    vdk_Utils::Vektor3* position; /**< Posicion en el mundo */
    vdk_Utils::Vektor3* scale; /**< Escala */
    vdk_Utils::Katernion* rotation; /** Quaternion de la rotacion */
};

/* PLANTILLA RENDEROBJECT 
{
    className = "class vdk_basic_components::RenderObject",
    isEnable = true,
    id = X --Identificador unico componente
    initializationVariables = {
        {name = "mesh", value = "-MESHNAME-", type0="string"}
    }
}
*/

VDK_API class RenderObject : public vdk_EC::Component
{
public:
    //TODO: implementar constructor por copia, se usa en el instantiate, asi que debe
    //ser una copia profunda generando un nuevo objeto en el motor de tecnologia correspondiente si es necesario
    RenderObject(const RenderObject& other) = default;

    virtual Component* clone() const override {
        return new RenderObject(*this);
    }

    //TODO: implementar onSceneChange, al igual que en el constructor por copia, se debe tener en cuenta 
    //la gestion en la escena de los motores de tecnologia y si es necesario hacer una copia profunda y destruir la instancia original
    //void onSceneChange(const vdk_EC::Scene* scene) override;


    void awake() override;

    void start() override;
    //@brief metodo para llamar a UpdateAnimations para las animaciones y actualizar la posción del objetos
    void update() override;

    void onEnable() override;

    void onDisable() override;

    void onDestroy() override;

    void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;

    

    /**
     * @brief Ejecuta la animacion especificada por el string, puede ser una animacion ya existente o una creada con los keyframes.
     * @string Nombre de la animacion
     * @bool Loop
     */
    VDK_API void PlayAnimation(std::string animationName, bool loop);
    
    VDK_API void PauseAnimation(std::string animationName);
    /**
     * @brief Detiene la animacion dada un nombre
     * @string Nombre de la animacion
     */
    VDK_API void StopAnimation(std::string animationName);


    // @brief Setea el material de la entidad
    // @param material Nombre del material
    VDK_API void SetMaterial(std::string material);
    VDK_API void changeMesh(std::string mesh);

    /**
     * @brief Crea un animationState en base a keyframes de movimiento de la entidad, sirve para animaciones sin input, cutscenes o movimientos de cámara principalmente.
     * 
     * @param Nombre de la animacion
     * @param Vector con todos los keyframe de la animacion.
     * @param Tiempo en segundos de la animacion
     */
    VDK_API void AddKeyframeAnimation(std::string name, float time, std::vector<vdk_basic_components::Keyframe> keyframes);
    
    RenderObject() {};
    ~RenderObject() {};

  

private:
    /**
     * @brief Actualiza el animationState activo.
     * @float deltaTime
     */
    void UpdateAnimations(float deltaTime);

    std::string _meshName;
    std::string _materialName;
    Ogre::Entity *_OgreEnt = nullptr;
    Ogre::SceneNode *_node = nullptr;
    std::unordered_map<std::string, Ogre::AnimationState *> _animationStates;
    vdk_render::RenderManager *_rdrManager = nullptr;

    vdk_EC::Transform *_transform = nullptr;

};

}
#endif
