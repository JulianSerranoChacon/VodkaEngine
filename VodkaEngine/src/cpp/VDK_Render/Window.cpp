#include "Window.h"
#include <Ogre.h>
#include <RenderManager.h>
#include <../../../../SDL/include/SDL.h>
#include <../../../../SDL/include/SDL_syswm.h>

namespace vdk_render
{
VDK_API Window::Window(const std::string &title, int x, int y, int width, int height,
                       bool initRender)
{
    // Allocate memory for windowInfo (assume it's defined in RenderManager)
    _winInfo = new windowInfo();
    _winInfo->title = title;
    _winInfo->x = x;
    _winInfo->y = y;
    _winInfo->width = width;
    _winInfo->height = height;

    // Create the SDL window
    _window = SDL_CreateWindow(title.c_str(), x, y, width, height, SDL_WINDOW_SHOWN);

    // Get the window identifier and add it as a parameter
    SDL_SysWMinfo wmInf;
    SDL_VERSION(&wmInf.version);
    SDL_GetWindowWMInfo(_window, &wmInf);
    _windowIdentifier = (void *)wmInf.info.win.window;

    _winInfo->params["externalWindowHandle"] = std::to_string((size_t)_windowIdentifier);

    // Initialize Ogre rendering if the parameter is passed
    if(initRender)
    {
        Window::initRender();
    }
}

VDK_API Window::~Window()
{
    delete _winInfo;            // Clean up windowInfo
    SDL_DestroyWindow(_window); // Destroy the SDL window
}

VDK_API SDL_Window *Window::getWindow()
{
    return _window;
}

VDK_API std::string Window::getWindowIdentifier()
{
    return std::to_string((size_t)_windowIdentifier);
}

VDK_API void Window::initRender()
{
    // Set default rendering parameters
    _winInfo->params["FSAA"] = "4";
    _winInfo->params["vsync"] = "true";

    // Initialize rendering with the current window info
    Window::initRender(_winInfo);
}

VDK_API void Window::initRender(windowInfo *winInfo)
{
    // Get the RenderManager instance and initialize rendering
    _renderManager = vdk_render::RenderManager::getInstance();
    _renderManager->initRenderFromWindow(winInfo);
}
} // namespace vdk_render