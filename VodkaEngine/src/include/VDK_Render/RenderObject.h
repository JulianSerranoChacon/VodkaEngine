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
#include <OgrePrerequisites.h>

namespace Ogre
{
class SceneNode;
class Entity;
class AnimationState;
} // namespace Ogre



namespace vdk_render
{
class RenderManager; 


/**
 * @struct Keyframe
 * @brief Keyframe para poder crear animaciones con keyframe.
 */
VDK_API struct Keyframe
{
    float time; /**< Tiempo en segundos del keyframe*/
    Ogre::Vector3* transform; /**< Posicion en el mundo */
    Ogre::Vector3* scale; /**< Escala */
    Ogre::Quaternion* rotation; /** Quaternion de la rotacion */
};

VDK_API class RenderObject
{
public:
	//@brief constructora de un RenderObject a partir de un nombre. El RenderObject tiene que estar contenido en la carpeta
    //@brief assets
    //@string nombre del archivo
    VDK_API RenderObject(std::string animationName);

    //@brief método para actualizar la posición, rotación y escala del objeto. Llama a UpdateAnimations para las animaciones
    //@float deltaTime
    VDK_API void Update(float deltaTime);

    /**
     * @brief Ejecuta la animacion especificada por el string, puede ser una animacion ya existente o una creada con los keyframes.
     * @string Nombre de la animacion
     * @bool Loop
     */
    VDK_API void PlayAnimation(std::string animationName, bool loop);
    /**
     * @brief Detiene la animación dada un nombre
     * @string Nombre de la animacion
     */
    VDK_API void StopAnimation(std::string animationName);

    /**
     * @brief Crea un animationState en base a keyframes de movimiento de la entidad, sirve para animaciones sin input, cutscenes o movimientos de cámara principalmente.
     * 
     * @param Nombre de la animación
     * @param Vector con todos los keyframe de la animacion.
     * @param Tiempo en segundos de la animación
     */
    VDK_API void AddKeyframeAnimation(std::string name, float time, std::vector<vdk_render::Keyframe> keyframes);

    VDK_API Ogre::SceneNode *getNode();

    //métodos temporales (hasta que tengamos transform)
    VDK_API void setScale(float x, float y, float z);
    VDK_API void setPos(float x, float y, float z);

    VDK_API void pitch(float a);
    ~RenderObject();
private:
    /**
     * @brief Actualiza el animationState activo.
     * @float deltaTime
     */
    VDK_API void UpdateAnimations(float deltaTime);


    Ogre::Entity *_OgreEnt = nullptr;
    Ogre::SceneNode *_node = nullptr;
    std::unordered_map<std::string, Ogre::AnimationState *> _animationStates;
    RenderManager *_rdrManager = nullptr;

    //referencia a nuestra entidad tmbbn

};

}
 #endif


