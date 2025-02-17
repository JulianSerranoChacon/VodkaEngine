#pragma once
#ifndef ACTION_H
#define ACTION_H
#include <functional>
#include <list>
#include <variant>
#include <SDL_events.h>

namespace vdk_input
{

/**
 * @brief Clase que almacena el concepto accion
 * Una accion relaciona una serie de inputs (Esto se hara mediante uno o varios hashmaps) con una
 * serie de callbacks
 */
class Action
{

public:
    enum class ActionType { BUTTTON, VALUE };

    struct ActionContext
    {
        ActionType type;

        union
        {
            bool presed;
            float value;
            /*Vector2?? si tenemos soporte igual puede llegar a ser interesnate aunque no tengo muy
             * clara la gestion de ejes*/
        };
    };

    using ActionCall = std::function<void(const ActionContext &)>;

    Action();

    ~Action();

    /**
     * @brief procesara los valores del sdl event limitando lo que sea necesario
     * @param ev SDL event that will be procesed
     */
    void proccesEvent(const SDL_Event& ev);

private:

    bool toUpdate;
    /**
     * @brief funciones asociadas a la actualizacion de esta accion
     */
    std::list<ActionCall> _suscribedFunctions;
    /**
     * @brief estado actual de la accion
     */
    ActionContext status;
};
} // namespace vdk_input

#endif
