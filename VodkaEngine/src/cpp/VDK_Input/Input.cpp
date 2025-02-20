#include <iostream>

#include <SDL.h>

#include "Input.h"

vdk_input::Input::Input()
{
}

vdk_input::Input::~Input()
{
}

void vdk_input::Input::init()
{
    std::cout << "Inicializando Modulo de Input\n";
    if(SDL_InitSubSystem(SDL_INIT_EVENTS | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER) < 0)
    {
        std::cerr << SDL_GetError();
    }
}

void vdk_input::Input::free()
{
    std::cout << "Cerrando Modulo de Input\n";
    SDL_QuitSubSystem(SDL_INIT_EVENTS | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER);
}
