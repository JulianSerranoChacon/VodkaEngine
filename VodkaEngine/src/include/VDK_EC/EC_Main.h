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
    VDK_API class MyComponent : public Component {
    public:
        MyComponent() {};
        ~MyComponent() {};


        void initSerializedFields(std::unordered_map<std::string, SerializedObject> const& map) override {

            std::cout << "Inicializando componente del motor" << std::endl;
        }

        void update() override {
            std::cout << "Update de componente del motor "<< x << std::endl;
            x++;
        }
        int x = 0;

    };

    class AAA : public Component{
        int x;

        Reference<MyComponent> myComponent22 = Reference<MyComponent>();
        Reference<MyComponent> myComponent;
        Reference<AAA>* a = new Reference<AAA>();
        Reference<GameObject> g;
        //Reference<AAA*> aptr;

    public:
        void aaa() {
            //a->isValid();
            //myComponent.

            MyComponent* m;
            m->awake();

            myComponent->awake();

            a->get()->awake();


        }
        //Component::Reference<int> xx;
        //Component::Reference<int> myComponent222 = Component::Reference<int>(nullptr);
    };


	VDK_API void helloEC();


}






#endif