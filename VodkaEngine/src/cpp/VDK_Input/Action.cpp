#include "Action.h"

vdk_input::Action::Action(ActionType type)
{
    _toUpdate = false;
    _status.type;
    _status.presed = false;
}

vdk_input::Action::~Action()
{
}

void vdk_input::Action::proccesEvent(const SDL_Event &ev)
{

}

void vdk_input::Action::updateCalls()
{
    for (auto& call : _suscribedFunctions) {
        call(_status);
    }
}

void vdk_input::Action::suscribe(const ActionCall &call)
{
    _suscribedFunctions.push_back(call);
}

void vdk_input::Action::unsuscribe(const ActionCall &call)
{
    _suscribedFunctions.remove(call);
}
