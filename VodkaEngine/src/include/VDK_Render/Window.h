#pragma once

#ifndef WINDOW_H
#define WINDOW_H

#ifdef EXPORTING_LIB // If we are compiling the DLL (exporting functions)
#define VDK_API __declspec(dllexport) // Export functions
#else // If we are using the DLL (importing functions)
#define VDK_API __declspec(dllimport) // Import functions
#endif

//#include <Ogre.h>
#include <string>

struct SDL_Window;

namespace Ogre
{
//class NameValuePairList;
}

namespace vdk_render
{
class RenderManager;

// Forward declaration of windowInfo (assume it's defined in RenderManager)
struct windowInfo;

class Window
{
public:
    // Constructor for SDL window with parameters. Optionally initialize Ogre rendering.
    VDK_API Window(const std::string &title, int x, int y, int width, int height,
                   bool initRender = false);
    // Destructor for SDL window
    VDK_API ~Window();
    // Returns a pointer to the SDL window
    VDK_API SDL_Window *getWindow();
    // Returns the window identifier
    VDK_API std::string getWindowIdentifier();

    // Returns the window info
    VDK_API windowInfo *getWindowInfo() { return _winInfo; }

    // Initializes Ogre rendering. If no parameters are passed, it uses the SDL window's parameters.
    VDK_API void initRender();
    VDK_API void initRender(windowInfo *winInfo);

private:
    windowInfo *_winInfo; // Use the windowInfo from RenderManager
    RenderManager *_renderManager;
    SDL_Window *_window;
    void *_windowIdentifier;
};
} // namespace vdk_render

#endif