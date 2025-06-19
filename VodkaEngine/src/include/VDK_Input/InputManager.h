#pragma once

#ifndef INPUT_H
#define INPUT_H

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include <SDL_gamecontroller.h>

#include "Action.h"
#include "ActionMap.h"

// #define bindActionToFunc(Act, func) Act.suscribe(std::bind(func, , std::placeholders::_1))

// atajo para vincular una accion a una funcion

namespace Ogre
{
class RenderWindow;
}

namespace vdk_render
{
class Window;
}

namespace vdk_core
{
class EngineCore;
}

namespace vdk_input
{

struct Action::ActionContext;

/**
 * @brief Clase encargada de gestionar todos los eventos de input
 *
 * @details Inputs como el teclado, el raton o el mando se procesaran atraves de un ActionMap
 * mientras que eventos como la ventana o la conexion y desconexion de mandos se delegaran a
 * otros sistemas para responder ante la informacion del evento
 *
 * @sa Action, ActionMap
 *
 */
VDK_API class InputManager
{

public:


    VDK_API static vdk_input::InputManager *getInstance();


    /**
     * @brief indica si se ha llamado al evento de cerrar la ventana
     * @return true si se quiere cerrar el juego
     */
    VDK_API inline bool getQuit() { return _quit; };



    /**
     * @brief Enlaza una accion a una tecla indicado por key
     * @param key Tecla a enlazar
     * @param name Nombre de la accion
     * @return true si ha sido posible enlazar
     */
    VDK_API bool bindAction(SDL_Scancode key, const std::string &name);

    /**
     * @brief Desenlaza una accion a una tecla indicado por key
     * @param key Tecla a desenlazar
     * @param name Nombre de la accion
     * @return true si ha sido posible desenlazar
     */
    VDK_API bool unbindAction(SDL_Scancode key, const std::string& name);

    /**
     * @brief Enlaza una accion a un boton del mando indicado por button
     * @param button Boton del mando a enlazar
     * @param name Nombre de la accion
     * @return true si ha sido posible enlazar
     */
    VDK_API bool bindAction(SDL_GameControllerButton button, const std::string &name);

    /**
     * @brief Desenlaza una accion a un boton del mando indicado por button
     * @param button Boton del mando a desenlazar
     * @param name Nombre de la accion
     * @return true si ha sido posible desenlazar
     */
    VDK_API bool unbindAction(SDL_GameControllerButton button, const std::string& name);


    /**
     * @brief Enlaza una accion a un boton del raton indicado por button
     * @param button Boton del raton a enlazar (SDL_BUTTON_LEFT (1), SDL_BUTTON_RIGHT (3) o SDL_BUTTON_MIDDLE (2))
     * @param name Nombre de la accion
     * @return true si ha sido posible enlazar
     */
    VDK_API bool bindAction(uint8_t button, const std::string &name);

    /**
     * @brief Desenlaza una accion a un boton del raton indicado por button
     * @param button Boton del raton a desenlazar (SDL_BUTTON_LEFT (1), SDL_BUTTON_RIGHT (3) o SDL_BUTTON_MIDDLE (2))
     * @param name Nombre de la accion
     * @return true si ha sido posible desenlazar
     */
    VDK_API bool unbindAction(uint8_t button, const std::string& name);

    /**
     * @brief Enlaza una accion a un eje del mando indicado por axis
     * @param axis Eje al que asociar la accion
     * @param name Nombre de la accion
     * @return true si ha sido posible enlazar
     */
    VDK_API bool bindAction(SDL_GameControllerAxis axis, const std::string &name);

    /**
     * @brief Desenlaza una accion a un eje del mando indicado por axis
     * @param axis Eje al que asociar la accion
     * @param name Nombre de la accion
     * @return true si ha sido posible desenlazar
     */
    VDK_API bool unbindAction(SDL_GameControllerAxis axis, const std::string& name);

    /**
     * @brief Enlaza una accion al movimiento del raton
     * @param name Nombre de la accion
     * @return true si ha sido posible enlazar
     */
    VDK_API bool bindAction(const std::string &name);

    /**
     * @brief Desenlaza una acción de todos sus acciones
     * @param name Nombre de la accion
     */
    VDK_API void removeAction(const std::string& name);

    /**
     * @brief Crea en el mapa de acciones una accion con el tipo y nombre indicado
     * @param type Tipo de procesamiento de la accion
     * @param name Nombre de la accion
     * @return
     */
    VDK_API vdk_input::Action *addAction(vdk_input::Action::eActionType type,
                                         const std::string &name);

    /**
     * @brief Vincula una funcion a una accion para que la accion llame a la funcion
     * @param name Nombre de la accion
     * @param func Encapsulacion de la funcion a llamar
     * @return 
     */
    VDK_API void bindActionToFunc(const std::string &name,
                                  const vdk_input::Action::ActionCall &func, void* ins);

    /**
     * @briefincula una funcion a una accion para que la accion deje de llamar a la funcion
     * @param name Nombre de la accion
     * @param func Encapsulacion de la funcion que se quiere desvincular
     * @return 
     */
    VDK_API void unbindActionToFunc(const std::string &name,
                                    const vdk_input::Action::ActionCall &func, void* ins);

    

    /**
     * @brief Determina y enlaza las teclas que se usaran para procesar el teclado como si fuera un
     * joystick2D
     * @param name nombre de la accion a enlazar
     * @param up
     * @param down
     * @param left
     * @param right
     */
    VDK_API void setKeyAxis(const std::string & name,SDL_Scancode up, SDL_Scancode down,
                                               SDL_Scancode left, SDL_Scancode right);
    
    /**
     * @brief Desregistra los eventos de keyaxis
     */
    VDK_API void unbindKeyAxis(const std::string& name, SDL_Scancode up, SDL_Scancode down, 
                                               SDL_Scancode left,SDL_Scancode right);
    
    /**
     * @brief Devuelve la altura de la ventana
     * @return Altura de la ventana
     */
    VDK_API int getWindowHeith();


    /**
     * @brief Devuelve el ancho de la ventana
     * @return Ancho de la ventana
     */
    VDK_API int getWindowWidth();

    /**
     * @brief Devuelve el valor de la sensiblidad del raton
     * @return Devuelve el valor de la sensibilidad del raton
     */
    VDK_API inline float getMouseSense() { return _mouseSenese; }

    /**
     * @brief Establece el valor que tendra la sensibilidad del raton
     * @param sennse Sensiblidad del raton
     * @return 
     */
    VDK_API inline void setMouseSense(float sennse) { _mouseSenese; }

    /**
    * @brief Controla si se muestra el raton y si se bloquea el movimiento del cursor en pantalla
    *
    * Estas funciones son ideales para cambiar de modo juego a UI entre otras muchas funcionalidades
    * @param lock
    * @return
    */
    VDK_API void lockMouse(bool lock);

    /**
     * @brief Devuelve si el raton esta bloqueado en pantalla
     * @return Estado del raton (bloqueado o no bloqueado)
     */
    VDK_API bool isMouseLocked() { return _mouseLocked; }

    /**
     * @brief Vincula unas funcion void() para ejecutarse al ganar el foco de la ventana de juego
     * 
     * Ideal para bloquear el cursor a la pantalla o hacerlo invisible en el caso de un shooter 
     */
    VDK_API void bindFunctionToWindowsFocusGained(const std::string& funcName, std::function<void()> func);

    VDK_API void unbindFunctionToWindowsFocusGained(const std::string& funcName);

    /**
    * @brief Vincula unas funcion void() para ejecutarse al perder el foco de la ventana de juego
    *
    * Ideal para bloquear el cursor a la pantalla o hacerlo invisible en el caso de un shooter
    */
    VDK_API void bindFunctionToWindowsFocusLost(const std::string& funcName, std::function<void()> func);

    VDK_API void unbindFunctionToWindowsFocusLost(const std::string& funcName);

    /**
     * @brief Indica si la ventana tiene el foco
     * @return true tiene foco, false no lo tiene
     */
    VDK_API inline bool isWindowFocused() { return _windowFocused; }

    /**
     * @brief limpia los eventos de ventana
     *  
     * Esta funcion se llama previo a cerra el juego para evitar referencias a memoria invalida
     */
    VDK_API inline void unregisterWindowFocusEvents() { _focusGainedEvent.clear(); _focusLostEvent.clear(); };

    VDK_API void addUIAction();

    VDK_API void removeUIAction();
private:


    /**
     * @brief Inicializa el sistema de Input
     *
     * El sistema de input necesita que exista al menos una ventana para poder inicializarse
     * @param win Puntero a Window que observar
     */
    VDK_API static void init(vdk_render::Window* win);

    VDK_API void initPriv(vdk_render::Window* win);

    /**
     * @brief Cierra el sistema de Input
     */
    VDK_API static void close();


    /**
     * @brief Actualiza el sistema de input
     *
     * Consume todos los eventos de input de la cola y actualiza las acciones del mapa de acciones
     * que tiene asociado
     *
     */
    VDK_API void update();



    /**
     * @brief Devuelve un puntero a Action si existe una registrada con ese nombre
     * si no devuelve nullptr
     * @param name nombre de la acci�n
     * @return Action con el name. En caso de no existir devuelve nullptr
     */
    VDK_API Action *getAction(const std::string &name);



    InputManager() = default;
    ~InputManager() = default;




    static vdk_input::InputManager *_instance;

    /**
     * @brief Puntero a SDL_GameController que servira para gestionar la conexion y desconexion de
     * un mando
     */
    SDL_GameController *_gamePad = nullptr;
    /**
     * @brief Mapa de acciones
     */
    ActionMap _actionMap;

    /**
     * @brief inidca si se quiere cerrar la aplicacion
     */
    bool _quit = false;

    /**
     * @brief Ventana actual que sera informada de los eventos
     */
    vdk_render::Window *_currentWindow;

    /**
     * @brief Vector de acciones que se lanzaran cuando la ventana sea seleccionada
     * 
     * Esta lista no se abstrae como accion ya que es un caso particular muy especifico
     */
    std::unordered_map<std::string, std::function<void()>> _focusGainedEvent;

    /**
     * @brief Vector de acciones que se lanzaran cuando la ventana sea seleccionada
     *
     * Esta lista no se abstrae como accion ya que es un caso particular muy especifico
     */
    std::unordered_map<std::string, std::function<void()>> _focusLostEvent;

    float _mouseSenese = 50.0;

    bool _mouseLocked = false;

    bool _windowFocused;

    //CLASES FRIEND

    //para que solo EngineCore puede llamar a init,close y update, y el usuario no pueda hacerlo
    friend vdk_core::EngineCore;
};

/**
@brief Macro empleada para asociar una funcion a una Accion determinada

La funcion tiene que recibir como argumento un "const vdk_input::Action::ActionContext &context"

@param ActionName nombre de la accion a buscar
@param func puntero a la funcion que enlazar
@param context puntero a la instancia de la clase que tiene la funcion a llamar

*/
#define bindInputActionToFunc(ActionName, func, context) vdk_input::InputManager::getInstance()->bindActionToFunc(ActionName, std::bind(func, context, std::placeholders::_1),context)

/**
@brief Macro empleada para desasociar una funcion a una Accion determinada

La funcion tiene que recibir como argumento un "const vdk_input::Action::ActionContext &context"

@param ActionName nombre de la accion a buscar
@param func puntero a la funcion que enlazar
@param context puntero a la instancia de la clase que tiene la funcion a llamar
*/
#define unbindInputActionToFunc(ActionName, func, context) vdk_input::InputManager::getInstance()->unbindActionToFunc(ActionName, std::bind(func, context, std::placeholders::_1),context)
} // namespace vdk_input

#endif