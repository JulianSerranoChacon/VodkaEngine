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

    //@brief crea un quaternion a partir de cuatro números
    Katernion(const Ogre::Quaternion&);

    //@brief crea un quaternion a partir de cuatro números
    Katernion(const physx::PxQuat&);

    //@brief crea un quaternion a partir de un vector de rotaciones de Euler(en grados)
    Katernion(float roll, float pitch, float yaw);

    Ogre::Quaternion toOgreQuat();

    physx::PxQuat toPhysixQuat();

    inline Katernion operator*(Katernion other) 
    { 
        //esto es largo de cojones asiq vais a tener q confiar en mi
        return Katernion(_e * other._e - _x * other._x - _y * other._y - _z * other._z, //e
                         _e * other._x + _x * other._e + _y * other._z - _z * other._y, //x
                         _e * other._y + _y * other._e + _z * other._x - _x * other._z, //y
                         _e * other._z + _z * other._e + _x * other._y - _y * other._x);//z
    }

    inline void operator=(Ogre::Quaternion q)
    { 
        _e = q.w;
        _x = q.x;
        _y = q.y;
        _z = q.z;
    }

    inline void operator=(physx::PxQuat q)
    {
        _e = q.w;
        _x = q.x;
        _y = q.y;
        _z = q.z;
    }

    inline Katernion inverse() const
    {
        float normSq = _e * _e + _x * _x + _y * _y + _z * _z;
        if(normSq == 0)
            return Katernion(1, 0, 0, 0); // Evitar división por 0
        float invNorm = 1.0f / normSq;
        return Katernion(_e * invNorm, -_x * invNorm, -_y * invNorm, -_z * invNorm);
        
    }

private:
    float _e, _x, _y, _z;


};
};
#endif
