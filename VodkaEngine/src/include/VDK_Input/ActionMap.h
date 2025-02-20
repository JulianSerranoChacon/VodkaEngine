#pragma once
#ifndef ACTION_MAP_H
#define ACTION_MAP_H

#include <SDL_events.h>
#include <SDL_gamecontroller.h>
#include <unordered_map>
#include <unordered_set>
#include <string>

#include "Action.h"

namespace vdk_input
{

class ActionMap
{
    using ActionList = std::unordered_map<std::string,Action>;

    struct HashIt
    {
        std::size_t operator()(const ActionList::iterator& it) const noexcept {
            return std::hash<std::string>()((*it).second._actionName);
        }
    };

    using ActionItList = std::unordered_set<ActionList::iterator,HashIt>;

public:
    ActionMap();
    ~ActionMap();

    /**
     * @brief enlaza una tecla a una accion indicada
     * @param key tecla a pulsar para desencadenar la accion
     * @param action accion a vincular
     */
    void bindAction(SDL_Scancode key,Action&& action);
    void bindAction(SDL_GameControllerButton button,Action&& action);
    void bindAction(uint8_t key,Action&& action);

    void removeAction(const std::string& name);

    void updateKey(SDL_Event& ev);

    void updateActions();

private:

    std::unordered_map<SDL_Scancode, ActionItList> _keyboard;
    std::unordered_map<SDL_GameControllerButton, ActionItList> _gamepadButtons;
    std::unordered_map<uint8_t, ActionItList> _mouseButtons;


    //TODO gestionar ejes y posiciones y movimiento de raton

    ActionList _actionList;
};

} // namespace vdk_input
#endif // !ACTION_MAP_H
