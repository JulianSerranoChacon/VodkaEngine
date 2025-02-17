#pragma once
#ifndef ACTION_H
#define ACTION_H
#include <functional>
#include <list>

namespace vdk_input
{

using ActionCall = std::function<void()>;

/**
 * @brief Clase que almacena el concepto accion
 * Una accion relaciona una serie de inputs (Esto se hara mediante uno o varios hashmaps) con una
 * serie de callbacks
 */
class Action{

enum class ActionType {BUTTTON,VALUE};

struct ActionContext
{
    bool presed;
    float value;
};

public:
Action();
~Action();

private:
std::list<ActionCall> _suscribedFunctions;
};
} // namespace vdk_input

#endif
