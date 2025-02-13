#include <iostream>

#include <SDL.h>

#include "InputManager.h"

vdk_input::InputManager::InputManager()
{
}

vdk_input::InputManager::~InputManager()
{
}

void vdk_input::InputManager::init()
{
    //std::cout << "Inicializando Modulo de Input\n";
    //if(SDL_InitSubSystem(SDL_INIT_EVENTS | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER) < 0)
    //{
    //    std::cerr << SDL_GetError();
    //}
}

void vdk_input::InputManager::update()
{
    //SDL_Event ev;
    //while(SDL_PollEvent(&ev))
    //{
    //    std::cout << ev.type << "\n";
    //}
}

void vdk_input::InputManager::free()
{
    //SDL_QuitSubSystem(SDL_INIT_EVENTS | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER);
    //std::cout << "Modulo de Input cerrado\n";
}
