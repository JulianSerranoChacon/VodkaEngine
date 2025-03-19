#pragma once

#define _USE_MATH_DEFINES
#ifndef KATERNION_H
#define KATERNION_H
#include <foundation/PxQuat.h>
namespace Ogre
{
class Quaternion;
} 


namespace vdk_Utils
{
class Vektor3;

class Katernion
{
public:
    //
    //@brief inicializa al quaternion identidad (1, 0, 0, 0)
    Katernion() : _e(1), _x(0), _y(0), _z(0) {};
    //@brief crea un quaternion a partir de un número y un vector
    Katernion(float e, Vektor3 vec);
    //@brief crea un quaternion a partir de cuatro números
    Katernion(float e, float x, float y, float z) : _e(e), _x(x), _y(y), _z(z) {};

    Katernion(Ogre::Quaternion);

    Katernion(physx::PxQuat);

    Ogre::Quaternion toOgreQuat();

    physx::PxQuat toPhysixQuat();

private:
    float _e, _x, _y, _z;


};
};
#endif
