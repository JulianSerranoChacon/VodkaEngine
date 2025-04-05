#pragma once
#include "GameTestMain.h"

#include <iostream>

#include <VDK_EC/ComponentFactory.h>

#include "PlayerCamera.h"
#include "PlayerMovement.h"
#include "TestComponent.h"
#include "VDK_Input/InputManager.h"

void registerComponents()
{
    vdk_EC::ComponentFactory::getInstance()->registerComponent<TestComponent>();
    vdk_EC::ComponentFactory::getInstance()->registerComponent<PlayerMovement>();
    vdk_EC::ComponentFactory::getInstance()->registerComponent<PlayerCamera>();

    //Temporal hasta tener un fichero desde donde cargar todo esto
    vdk_input::InputManager* input = vdk_input::InputManager::getInstance();

    input->addAction(vdk_input::Action::eActionType::AXIS, "Move");
    input->getAction("Move")->setKeyAxis(
        SDL_SCANCODE_W, SDL_SCANCODE_S, SDL_SCANCODE_A, SDL_SCANCODE_D);
    input->bindAction(SDL_SCANCODE_W, "Move");
    input->bindAction(SDL_SCANCODE_S, "Move");
    input->bindAction(SDL_SCANCODE_A, "Move");
    input->bindAction(SDL_SCANCODE_D, "Move");
    input->bindAction(SDL_CONTROLLER_AXIS_LEFTX, "Move");
    input->bindAction(SDL_CONTROLLER_AXIS_LEFTY, "Move");

    // Salto
    input->addAction(vdk_input::Action::eActionType::BUTTON, "Jump");
    input->bindAction(SDL_SCANCODE_SPACE, "Jump");
    // Raton
    input->addAction(vdk_input::Action::eActionType::AXIS, "Look");
    input->bindAction(SDL_MOUSEMOTION, "Look");
    input->bindAction(SDL_CONTROLLER_AXIS_RIGHTX, "Look");
    input->bindAction(SDL_CONTROLLER_AXIS_RIGHTY, "Look");

}