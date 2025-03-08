#pragma once

#ifndef EC_MAIN_H
#define EC_MAIN_H

#include <iostream>



//incluir macros de exportacion/importacion
#include "Defs.h"


#include "Component.h"
#include "GameObject.h"
#include "Scene.h"




namespace vdk_EC {


    //provisional para testear
    class MyComponent : public Component {
    public:
        MyComponent() {};
        ~MyComponent() {};


        void initSerializedFields(std::unordered_map<std::string, SerializedObject> map) override {
            std::cout << "Inicializando componente del motor" << std::endl;
        }

        void update() override {
            std::cout << "Update de componente del motor" << std::endl;
        }

    };




	VDK_API void helloEC();

    /**
    * @brief esta funcion se encarga de registrar todos los componentes basicos del motor
    */
    VDK_API void registerEngineComponents();

}






#endif