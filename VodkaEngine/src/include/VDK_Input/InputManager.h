#pragma once

#ifndef INPUT_H
#define INPUT_H

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include <SDL_gamecontroller.h>

#include "ActionMap.h"

// #define bindActionToFunc(Act, func) Act.suscribe(std::bind(func, this, std::placeholders::_1))

// atajo para vincular una accion a una funcion
#define bindActionToFunc(Act, func, context) (Act).suscribe(std::bind(func, context, std::placeholders::_1))

namespace Ogre
{
class RenderWindow;
}

namespace vdk_input
{

struct Action::ActionContext;

/**
 * @brief Clase encargada de gestionar todos los eventos de input
 *
 * Inputs como el teclado, el raton o el mando se procesaran atraves de un mapa de acciones
 * mientras que eventos como la ventana o la conexion y desconexion de mandos se delegaran a
 * otros sistemas para responder ante la informacion del evento
 *
 */
VDK_API class InputManager
{
    // TODO hacer singleton el input manager o dar alguna forma de acceso al sistema por parte de
    // otros

public:
    VDK_API InputManager();
    VDK_API ~InputManager();

    /**
     * @brief Inicializa el sistema de input
     */
    VDK_API void init();

    /**
     * @brief Actualiza el sistema de input
     *
     * Consume todos los eventos de input de la cola y actualiza las acciones del mapa de acciones
     * que tiene asociado
     *
     */
    VDK_API void update();

    /**
     * @brief Cierra y libera el sistema de input
     */
    VDK_API void free();

    /**
     * @brief Devuelve un puntero a Action si existe una registrada con ese nombre
     * si no devuelve nullptr
     * @param name nombre de la acci�n
     * @return Action con el name. En caso de no existir devuelve nullptr
     */
    VDK_API Action *getAction(const std::string &name);

    // void bindAction(SDL_GameControllerButton button, Action &&action);

    // Funcion de prueba de tecla H
    void hello(const Action::ActionContext &);

    // Funcion de prueba de stick izquierdo
    void stickTest(const Action::ActionContext &);

    // Funcion de prueba de boton izquierdo del raton
    void mouseTest(const Action::ActionContext &);

    // funcion de prueba de boton A del mando
    void controllerButtonTest(const Action::ActionContext &);

    void testSound(const Action::ActionContext &);

    /**
     * @brief Enlaza una accion a una tecla indicado por key
     * @param key Tecla a enlazar
     * @param name Nombre de la accion
     * @return true si ha sido posible enlazar 
     */
    VDK_API bool bindAction(SDL_Scancode key, const std::string& name);

    /**
     * @brief Enlaza una accion a un boton del mando indicado por button
     * @param button Boton del mando a enlazar
     * @param name Nombre de la accion
     * @return true si ha sido posible enlazar 
     */
    VDK_API bool bindAction(SDL_GameControllerButton button, const std::string &name);

    /**
     * @brief Enlaza una accion a un boton del raton indicado por button
     * @param button Boton del raton a enlazar
     * @param name Nombre de la accion
     * @return true si ha sido posible enlazar 
     */
    VDK_API bool bindAction(uint8_t button, const std::string &name);

    /**
     * @brief Enlaza una accion a un eje del mando indicado por axis
     * @param axis Eje al que asociar la accion
     * @param name Nombre de la accion
     * @return true si ha sido posible enlazar 
     */
    VDK_API bool bindAction(SDL_GameControllerAxis axis, const std::string &name);

    /**
     * @brief Enlaza una accion al movimiento del raton
     * @param name Nombre de la accion
     * @return true si ha sido posible enlazar 
     */
    VDK_API bool bindAction(const std::string &name);


    // TEMP: para devolver la ventana al render de ogre
    VDK_API inline void *getWindowHandle() const { return _windowHandle; }

private:
    /**
     * @brief Puntero a SDL_GameController que servira para gestionar la conexion y desconexion de
     * un mando
     */
    SDL_GameController *_gamePad = nullptr;
    /**
     * @brief Mapa de acciones
     */
    ActionMap _actionMap;

    void *_windowIdentifier;

    SDL_Window *_window;

    bool _exitRequested=false;


    //TEMP: para pasar la ventana al render de ogre
    void *_windowHandle = nullptr;
};

} // namespace vdk_input

#endif