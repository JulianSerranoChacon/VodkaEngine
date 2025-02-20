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

#include<SDL_gamecontroller.h>

#include "ActionMap.h"

namespace vdk_input
{

struct Action::ActionContext;

/**
 * @brief Clase encargada de gestionar los eventos del input 
 */
VDK_API class InputManager
{
public:
    VDK_API InputManager();
    VDK_API ~InputManager();

    VDK_API void init();
    VDK_API void update();
    VDK_API void free();

    void hello(const Action::ActionContext &);

private:
    // Keyboard
    // Mouse
    // Controler
    SDL_GameController *_gamePad = nullptr;
    ActionMap _actionMap;
};

} // namespace vdk_input

#endif