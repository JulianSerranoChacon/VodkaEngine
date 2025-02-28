#include "Window.h"
#include "RenderManager.h"

vdk_render::Window::Window()
{
    _renderManager = vdk_render::RenderManager::getInstance();

    //_window = _renderManager->getWindow();
}

vdk_render::Window::~Window()
{
}

void vdk_render::Window::size(int width, int height)
{

}

void vdk_render::Window::position(int width, int height)
{
}

void vdk_render::Window::setFullscreen(bool fullScreen, int res_x, int res_y)
{
    _renderManager->setFullScreen(fullScreen, res_x, res_y);
}
