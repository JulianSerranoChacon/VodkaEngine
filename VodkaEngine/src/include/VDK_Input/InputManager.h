#pragma once

#ifndef INPUT_H
#define INPUT_H

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include <SDL_gamecontroller.h>

#include "ActionMap.h"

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
    //TODO hacer singleton el input manager o dar alguna forma de acceso al sistema por parte de otros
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
     * Consume todos los eventos de input de la cola y actualiza las acciones del mapa de acciones que tiene asociado
     * 
     */
    VDK_API void update();

    /**
     * @brief Cierra y libera el sistema de input
     */
    VDK_API void free();

    //Funcion de prueba de tecla H
    void hello(const Action::ActionContext &);

    //Funcion de prueba de stick izquierdo
    void stickTest(const Action::ActionContext &);

    //Funcion de prueba de boton izquierdo del raton
    void mouseTest(const Action::ActionContext &);

    //funcion de prueba de boton A del mando
    void controllerButtonTest(const Action::ActionContext &);

private:
    /**
     * @brief Puntero a SDL_GameController que servira para gestionar la conexion y desconexion de un mando
     */
    SDL_GameController *_gamePad = nullptr;
    /**
     * @brief Mapa de acciones
     */
    ActionMap _actionMap;
};

} // namespace vdk_input

#endif