#pragma once
#ifndef ACTION_MAP_H
#define ACTION_MAP_H

#include <SDL_events.h>
#include <SDL_gamecontroller.h>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "Action.h"

namespace vdk_input
{

class ActionMap
{
    using ActionList = std::unordered_map<std::string, Action>;

    struct HashIt
    {
        std::size_t operator()(const ActionList::iterator &it) const noexcept
        {
            return std::hash<std::string>()((*it).second._actionName);
        }
    };

    using ActionItList = std::unordered_set<ActionList::iterator, HashIt>;

public:
    ActionMap();
    ~ActionMap();

    /**
     * @brief enlaza una tecla a una accion indicada (emplear constructora de movimiento)
     * @param key tecla a pulsar para desencadenar la accion
     * @param action accion a vincular
     */
    void bindAction(SDL_Scancode key, Action &&action);

    /**
     * @brief enlaza un boton con la accion inidcada (emplear constructora de movimiento)
     * @param button SDL_GameControllerButton que llamara al evento
     * @param action accion a vincular
     */
    void bindAction(SDL_GameControllerButton button, Action &&action);

    /**
     * @brief enlaza un boton del raton con la accion indicada (emplear constructora de movimiento)
     * @param button indice del boton del raton que llamara al evento
     * @param action accion a vincular
     */
    void bindAction(uint8_t button, Action &&action);

    /**
     * @brief elimina la accion indicada por name del mapa de acciones
     * @param name nombre de la accion
     */
    void removeAction(const std::string &name);

    /**
     * @brief recibe el evento de SDL y procesa la informacion
     * @param ev evento de SDL
     */
    void updateKey(SDL_Event &ev);

    /**
     * @brief  
     */
    void updateActions();

private:
    std::unordered_map<SDL_Scancode, ActionItList> _keyboard;
    std::unordered_map<SDL_GameControllerButton, ActionItList> _gamepadButtons;
    std::unordered_map<uint8_t, ActionItList> _mouseButtons;

    // TODO gestionar ejes

    ActionList _actionList;
};

} // namespace vdk_input
#endif // !ACTION_MAP_H
