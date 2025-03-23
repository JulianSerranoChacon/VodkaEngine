//#pragma once
//
//namespace vdk_render
//{
//	class RenderManager;
//
//	class Window
//        {
//        public:
//            //@brief Constructor de la clase, busca el RenderManager y la ventana actual y la guarda
//            Window();
//            ~Window();
//
//            //@brief Cambia el tama�o de la ventana
//            //@param width Ancho de la ventana
//            //@param height Alto de la ventana
//            void size(int width, int height);
//
//            //@brief Cambia la posici�n de la ventana
//            //@param pos_x Posici�n en x
//            //@param pos_y Posici�n en y
//            void position(int pos_x, int pos_y);
//
//            //@brief Cambia la ventana a modo pantalla completa o cambia a modo ventana
//            //@param fullScreen Modo pantalla completa, true si se quiere poner en pantalla
//            //completa, false si no
//            //@param res_x Resoluci�n en x (opcional)
//            //@param res_y Resoluci�n en y (opcional)
//            //@note Si no se especifica res_x y res_y, se mantiene la resoluci�n actual
//            void setFullscreen(bool fullScreen, int res_x = -1, int res_y = -1);
//
//            void *getNativeHandle() const;
//
//        private:
//            RenderManager *_renderManager;
//            void *_windowHandle;
//        };
//}
