#pragma once

#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "Component.h"
#include "Defs.h"

#include <vector> //podemos cambiarlo por otra cosa, pero por ahora eso
namespace vdk_EC
{
VDK_API class Transform : public Component
{
public:
    inline std::vector<float> getPosition() { return position;
    }

    inline std::vector<float> getScale() { return scale;
    }

    inline std::vector<float> getRotation() { return rotation; 
    }



protected:
    VDK_API Transform(std::vector<float> &pos); //Etc etc en cuanto haya vector será pos = vector(0), scale = vector(1) y los cuaterniones nada


private:
    GameObject *parent;
    std::vector<GameObject *> children;

    //por ahora los vectores son vectores literal. cuando esten bien los comento bien
    std::vector<float> position;
    std::vector<float> scale;
    //me voy a cagar encima proximamente
    std::vector<float> rotation;


    VDK_API void setActiveAllChildren(bool active);


public:
    //para que GameObject pueda acceder a métodos privados
    friend class GameObject;
};


} // namespace vdk_EC
#endif
