#pragma once

#ifndef EC_MAIN_H
#define EC_MAIN_H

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

        
    };




	VDK_API void helloEC();

}






#endif