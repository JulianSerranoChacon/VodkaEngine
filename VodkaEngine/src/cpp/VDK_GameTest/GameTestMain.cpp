#pragma once
#include "GameTestMain.h"

#include <iostream>

#include <VDK_EC/ComponentFactory.h>

#include "PlayerCamera.h"
#include "ChangeSceneTest.h"
#include "PlayerMovement.h"
#include "TestComponent.h"
#include "VDK_Input/InputManager.h"
#include "SinbadTestDance.h"
#include "PlayerShoot.h"
#include "UserComponentTest.h"

void registerComponents()
{
    vdk_EC::ComponentFactory::getInstance()->registerComponent<TestComponent>();
    vdk_EC::ComponentFactory::getInstance()->registerComponent<PlayerMovement>();
    vdk_EC::ComponentFactory::getInstance()->registerComponent<PlayerCamera>();

    vdk_EC::ComponentFactory::getInstance()->registerComponent<ChangeSceneTest>();

    vdk_EC::ComponentFactory::getInstance()->registerComponent<SinbadTestDance>();
    vdk_EC::ComponentFactory::getInstance()->registerComponent<PlayerShoot>();


    vdk_EC::ComponentFactory::getInstance()->registerComponent<UserComponentTest>();


    //Temporal hasta tener un fichero desde donde cargar todo esto
    vdk_input::InputManager* input = vdk_input::InputManager::getInstance();

    input->addAction(vdk_input::Action::eActionType::AXIS, "Move");
    input->setKeyAxis("Move", SDL_SCANCODE_W, SDL_SCANCODE_S, SDL_SCANCODE_A, SDL_SCANCODE_D);
    input->bindAction(SDL_CONTROLLER_AXIS_LEFTX, "Move");
    input->bindAction(SDL_CONTROLLER_AXIS_LEFTY, "Move");

    // Salto
    input->addAction(vdk_input::Action::eActionType::BUTTON, "Jump");
    input->bindAction(SDL_SCANCODE_SPACE, "Jump");
    // Mirar
    input->addAction(vdk_input::Action::eActionType::AXIS, "Look");
    input->bindAction("Look");
    input->bindAction(SDL_CONTROLLER_AXIS_RIGHTX, "Look");
    input->bindAction(SDL_CONTROLLER_AXIS_RIGHTY, "Look");
    // Disparar
    input->addAction(vdk_input::Action::eActionType::BUTTON, "Shoot");
    input->bindAction(SDL_MOUSEBUTTONDOWN, "Shoot");
    // Escape
    input->addAction(vdk_input::Action::eActionType::BUTTON, "Esc");
    input->bindAction(SDL_SCANCODE_ESCAPE, "Esc");

    // Para los botones de UI
    input->addAction(vdk_input::Action::eActionType::AXIS, "UIMouseButton");
    input->bindAction("UIMouseButton");
    input->bindAction(SDL_CONTROLLER_AXIS_RIGHTX, "UIMouseButton");
    input->bindAction(SDL_CONTROLLER_AXIS_RIGHTY, "UIMouseButton");    

    //cambiar de escena
    input->addAction(vdk_input::Action::eActionType::BUTTON, "ChangeScene");
    input->bindAction(SDL_SCANCODE_C, "ChangeScene");

    //test raycast
    input->addAction(vdk_input::Action::eActionType::BUTTON, "Raycast");
    input->bindAction(SDL_SCANCODE_R, "Raycast");
}