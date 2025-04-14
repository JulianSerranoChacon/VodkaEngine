#pragma once

#ifndef WINDOW_H
#define WINDOW_H

// #ifdef EXPORTING_LIB // If we are compiling the DLL (exporting functions)
// #define VDK_API __declspec(dllexport) // Export functions
// #else // If we are using the DLL (importing functions)
// #define VDK_API __declspec(dllimport) // Import functions
// #endif

#include <map>
#include <string>
#include <SDL_events.h>
#include "../VDK_Utils/checkML.h"

struct SDL_Window;

namespace Ogre
{
class RenderWindow;
} // namespace Ogre

namespace vdk_input
{
class InputManager;
}

namespace vdk_render
{
class RenderManager;

/**
 * @brief Estructura que almacena los datos relevantes de la ventana
 */
struct WindowInfo
{
    std::string title;
    int x;
    int y;
    int width;
    int height;
};

/**
 * @brief Clase que representa la ventana del juego
 * 
 * La clase se encargara de almacenar la informacion necesaria para la gestion 
 * de la ventana por parte de los motores de tecnologias
 */
class Window
{
public:
    /**
     * @brief Crea una ventana redimensionable por el usuario
     * @param title Nombre de la ventana
     * @param x Posicion X en la pantalla
     * @param y Posicion Y en la pantalla
     * @param width Anchura de la ventana
     * @param height Altura de la ventana
     */
    Window(const std::string &title, int x, int y, int width, int height);

    /**
     * @brief Destruye la ventana y reduce  el contador de ventanas
     */
    ~Window();

    /**
     * @brief Devuele WindowInfo
     * @return WindowInfo de la ventana
     */
    WindowInfo &getWindowInfo() { return _winInfo; }

    /**
     * @brief Gestiona los eventos que le pueden llegar a una ventana
     * 
     * Ahora mismo se procesan redimensionamiento y reposiconamiento de ventana
     * @param ev Evento de ventana detectado por SDL
     */
    void manageWindowEv(SDL_WindowEvent& ev);

private:
    /**
     * @brief Informacion de la ventana
     */
    WindowInfo _winInfo;
    /**
     * @brief Puntero a la ventana de ogre
     */
    Ogre::RenderWindow *_ogreWindow = nullptr;
    /**
     * @brief Puntero a la ventana de SDL
     */
    SDL_Window *_window = nullptr;
    /**
     * @brief Handler de la ventana para windows
     */
    void *_windowHandler;
    /**
     * @brief Cantidad de ventanas existentes
     */
    static int _windowCount;

    friend RenderManager;
    friend vdk_input::InputManager;
};
} // namespace vdk_render

#endif