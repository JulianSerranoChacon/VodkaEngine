#pragma once

#ifndef RENDER_MANAGER_H
#define RENDER_MANAGER_H

// definimos la macro OGRE_DEBUG_NS_BEGIN/END para que al enlazar con VDK_Main no se queje
// importante usar solo punteros para no tener que incluir mas .h aqui (ya que entonces hay que
// incluirlos en el VDK_Main tambien)
#if defined(_MSC_VER) && defined(_DEBUG)
#define OGRE_DEBUG_NS_BEGIN namespace DEBUG_BUILD_REQUIRED {
#define OGRE_DEBUG_NS_END }

#include <map>
#include <string>

namespace Ogre
{
namespace DEBUG_BUILD_REQUIRED
{
}

using namespace DEBUG_BUILD_REQUIRED;
} // namespace Ogre
#else
#define OGRE_DEBUG_NS_BEGIN
#define OGRE_DEBUG_NS_END
#endif

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

namespace Ogre
{
OGRE_DEBUG_NS_BEGIN
    class Root;
OGRE_DEBUG_NS_END
    class RenderSystem;
class RenderWindow;
class SceneManager;
class SceneNode;
class OverlaySystem;
} // namespace Ogre

//#include <VDK_Utils/checkML.h>
#include <VDK_Utils/Vektor.h>
#include <VDK_Utils/Katernion.h>
#include <OgreVector3.h>



namespace vdk_core {

class EngineCore;

}


class SGTechniqueResolverListener;

namespace vdk_render
{
class RenderObject;
class CameraComponent;

struct WindowInfo;
class Window;
VDK_API class RenderManager
{
public:
    //@brief para acceder a la instancia del Singleton
    VDK_API static RenderManager* getInstance();


    //@brief pasa de vektor a vector de ogre
    //@param v vektor a convertir
    VDK_API inline static const Ogre::Vector3& vektorToOgre(vdk_Utils::Vektor3 v)
    {
        return Ogre::Vector3(v.getX(), v.getY(), v.getZ());
    }

    //@brief pasa de vector de ogre a vektor
    //@param v vector a convertir
    VDK_API inline static const vdk_Utils::Vektor3& ogreToVektor(Ogre::Vector3 v)
    {
        return vdk_Utils::Vektor3(v.x, v.y, v.z);
    }

    VDK_API inline static const vdk_Utils::Katernion& ogreToKaternion(Ogre::Quaternion q)
    {
        return vdk_Utils::Katernion(q.w, q.x, q.y, q.z);
    }

    VDK_API inline static const Ogre::Quaternion& katernionToOgre(vdk_Utils::Katernion q)
    {
        return Ogre::Quaternion(q.getW(), q.getX(), q.getY(), q.getZ());
    }

    //@brief Devuelve el puntero al sceneManager de Ogre
    //@return puntero al sceneManager;
    VDK_API inline Ogre::SceneManager* getSceneManager() { return _sceneManager; }

    // @brief Devuelve el puntero a Window gestionada por el RenderManager
    // @return puntero a Window
    VDK_API inline Window* getWindow() { return _mainWindow; }

    // @brief Devuelve el puntero a la RenderWindow, ventana de la escena de Ogre
    // @breif puntero a Ogre::RenderWindow
    VDK_API inline Ogre::RenderWindow* getOgreWindow() { return _mainOgreWindow; }

    VDK_API void deleteOgreOverlay();

    // @brief ajusta la luz global ambiental
    VDK_API void setAmbientLight(vdk_Utils::Vektor3 v);

    // @brief pone un fondo a partir de una ruta de imagen
    VDK_API void setSkyPlane(const std::string& text);
private:


    //@brief crea e inicializa la instancia del Singleton
    VDK_API static void init();

    //destruye la instancia del Singleton
    VDK_API static void close();

    //@brief renderiza un unico frame
    VDK_API void renderFrame();




private:
    //@brief Inicializa los grupos de recursos de ogre accediendo al resources.cfg situado en la
    // carpeta dependencies/ogre
    VDK_API void initResourceGroups();
    RenderManager();
    ~RenderManager();

    //@brief Inicializa el render de Ogre
    VDK_API void initRender();

    void freeRender();

    Ogre::Root* _root = nullptr; /**< Root de Ogre */
    Ogre::RenderSystem* _renderSystem = nullptr;
    Ogre::SceneManager* _sceneManager = nullptr; /**< SceneManger de Ogre */
    SGTechniqueResolverListener* _listener = nullptr;

    Ogre::OverlaySystem *_overlaySystem; /**< OverlaySystem para la UI */
    
    Window* _mainWindow = nullptr; /**< Ventana SDL */
    Ogre::RenderWindow* _mainOgreWindow = nullptr; /**< Ventana Ogre */

    bool lockedMouse = false;

    VDK_API static RenderManager* instance;


    //CLASES FRIEND

    //para que solo EngineCore puede llamar a init,close y render, y el usuario no pueda hacerlo
    friend vdk_core::EngineCore;


};
} // namespace vdk_render

#endif