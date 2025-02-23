#include "Action.h"

vdk_input::Action::Action(ActionType type, std::string actionName)
{
    _actionName = actionName;
    _toUpdate = false;
    _status.type = type;
    _status.pressed = false;
}

vdk_input::Action::~Action()
{
}

void vdk_input::Action::processEvent(const SDL_Event &ev)
{
}

void vdk_input::Action::updateCalls()
{
    for(auto &call : _suscribedFunctions)
    {
        call(_status);
    }
    _toUpdate = false;
}

vdk_input::Action::ActionCallList::iterator vdk_input::Action::suscribe(ActionCall call)
{
    _suscribedFunctions.push_back(call);
    return --_suscribedFunctions.end();
}

void vdk_input::Action::unsuscribe(vdk_input::Action::ActionCallList::iterator it)
{
    _suscribedFunctions.erase(it);
}

void vdk_input::Action::processKeyboardEv(SDL_KeyboardEvent &ev)
{
    /*
    Aparentemente todos los process* son el mismo codigo
    pero hace falta diferenciar cada miembro de la union que es Keyboard event
    */
    switch(_status.type)
    {
        case vdk_input::Action::ActionType::BUTTON:
            _status.pressed = ev.state == SDL_PRESSED;
            break;
        case vdk_input::Action::ActionType::VALUE:
            if(ev.state == SDL_PRESSED)
            {
                _status.value = 1.0f;
            } else
            {
                _status.value = 0.0f;
            }
            break;
        default:
            break;
    }
}

void vdk_input::Action::processMouseButtonEv(SDL_MouseButtonEvent &ev)
{
    switch(_status.type)
    {
        case vdk_input::Action::ActionType::BUTTON:
            _status.pressed = ev.state == SDL_PRESSED;
            _status.mouse.x = ev.x;
            _status.mouse.relX = 0;
            //_status.pressed = ev.state == SDL_PRESSED;
            break;
        case vdk_input::Action::ActionType::VALUE:
            if(ev.state == SDL_PRESSED)
            {
                _status.value = 1.0f;
            } else
            {
                _status.value = 0.0f;
            }
            _status.mouse.x = ev.x;
            _status.mouse.relX = 0;
            break;
        default:
            break;
    }
}

void vdk_input::Action::processMouseMotion(SDL_MouseMotionEvent &ev)
{
    switch(_status.type)
    {
        case vdk_input::Action::ActionType::VALUE:
            _status.mouse.x = ev.x;
            _status.mouse.relX = ev.xrel;
            break;
        default:
            break;
    }
}

void vdk_input::Action::processControllerButton(SDL_ControllerButtonEvent &ev)
{
    switch(_status.type)
    {
        case vdk_input::Action::ActionType::BUTTON:
            _status.pressed = ev.state == SDL_PRESSED;
            break;
        case vdk_input::Action::ActionType::VALUE:
            if(ev.state == SDL_PRESSED)
            {
                _status.value = 1.0f;
            } else
            {
                _status.value = 0.0f;
            }
            break;
        default:
            break;
    }
}

void vdk_input::Action::processControllerAxis(SDL_ControllerAxisEvent &ev)
{
    // TODO determinar la politica de gestion de los ejes
    switch(_status.type)
    {
        case vdk_input::Action::ActionType::BUTTON:
            _status.pressed = abs(ev.value) > _deadzone;
            break;
        case vdk_input::Action::ActionType::VALUE:
            if(ev.value > _deadzone)
            {
                _status.value = (float)(ev.value - _deadzone) / (SDL_JOYSTICK_AXIS_MAX - _deadzone);
            } else if(ev.value < -_deadzone)
            {
                _status.value = (float)(ev.value + _deadzone) / (SDL_JOYSTICK_AXIS_MIN + _deadzone);
            } else
            {
                _status.value = 0.0f;
            }

            break;
        default:
            break;
    }
}
