//#include "Window.h"
//#include "RenderManager.h"
//#include <OgreRenderWindow.h>
//#include <iostream>
//
//vdk_render::Window::Window()
//{
//    _renderManager = vdk_render::RenderManager::getInstance();
//
//    if(!_renderManager)
//    {
//        std::cerr << "Error: RenderManager no encontrado" << std::endl;
//        _windowHandle = nullptr;
//    } 
//    else
//    {
//        _renderManager->getWindow()->getCustomAttribute("WINDOW", &_windowHandle);
//    }
//    
//}
//
//vdk_render::Window::~Window() = default;
//
//void vdk_render::Window::size(int width, int height)
//{
//    _renderManager->changeWindowSize(width, height);
//}
//
//void vdk_render::Window::position(int pos_x, int pos_y)
//{
//    _renderManager->moveWindowTo(pos_x, pos_y);
//}
//
//void vdk_render::Window::setFullscreen(bool fullScreen, int res_x, int res_y)
//{
//    _renderManager->setFullScreen(fullScreen, res_x, res_y);
//}
//
//void *vdk_render::Window::getNativeHandle() const
//{
//    return _windowHandle;
//}
