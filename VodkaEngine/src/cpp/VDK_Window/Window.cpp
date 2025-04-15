#include "Window.h"
#include <OgreRenderWindow.h>
#include <SDL.h>
#include <SDL_syswm.h>

#include "DebugMain.h"

namespace vdk_render
{
int Window::_windowCount = 0;

Window::Window(const std::string &title, int x, int y, int width, int height)
{
    if(!SDL_WasInit(SDL_INIT_VIDEO))
    {
        SDL_InitSubSystem(SDL_INIT_VIDEO);
    }
    // Inicializamos la informacion de la ventana
    _winInfo.title = title;
    _winInfo.x = x;
    _winInfo.y = y;
    _winInfo.width = width;
    _winInfo.height = height;

    // Creamos la ventana de SDL
    _window = SDL_CreateWindow(title.c_str(), x, y, width, height,
                               SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if(_window == NULL)
    {
        vdk_debug::error(SDL_GetError());
    }
    _windowCount++;

    // obtenemos el handler de la ventana (esto deberia ser solo en windows)
    SDL_SysWMinfo wmInf;
    SDL_VERSION(&wmInf.version);
    SDL_GetWindowWMInfo(_window, &wmInf);
    _windowHandler = (void *)wmInf.info.win.window;
}

Window::~Window()
{
    if (_ogreWindow) {
        _ogreWindow->destroy();
    }
    if (_window) {
        SDL_DestroyWindow(_window); // Destroy the SDL window
    }
    _windowCount--;
    if(_windowCount <= 0)
    {
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
    }
}

void Window::manageWindowEv(SDL_WindowEvent &ev)
{
    if(ev.windowID == SDL_GetWindowID(_window))
    {
        switch(ev.event)
        {
            case SDL_WINDOWEVENT_MOVED:
                _winInfo.x = ev.data1;
                _winInfo.y = ev.data2;
                break;
            case SDL_WINDOWEVENT_RESIZED:
                _winInfo.width = ev.data1;
                _winInfo.height = ev.data2;
                _ogreWindow->resize(_winInfo.width, _winInfo.height);
                break;
        }
    }
}

} // namespace vdk_render