#pragma once

#ifndef RENDER_OBJECT_H
#define RENDER_OBJECT_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include <string>

namespace Ogre
{
class SceneNode;
class Entity;
class AnimationState;

} // namespace Ogre



namespace vdk_render
{
class RenderManager; 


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
    Ogre::AnimationState *_animationState = nullptr;
    RenderManager *_rdrManager = nullptr;

    //referencia a nuestra entidad tmbbn

};

}
 #endif


