#pragma once

#define _USE_MATH_DEFINES
#ifndef KATERNION_H
#define KATERNION_H

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

#include "Vektor.h"

namespace vdk_Utils
{

VDK_API class Katernion
{
public:
    //
    //@brief inicializa al quaternion identidad (1, 0, 0, 0)
    Katernion() : _w(1), _x(0), _y(0), _z(0) {};

    //@brief crea un quaternion a partir de un numero y un vector
    //@param e el valor de la parte real
    //@param vec el vector
    Katernion(float e, vdk_Utils::Vektor3 vec);

    //@brief crea un quaternion a partir de cuatro numeros
    //@param e la parte real
    //@param x el valor de la coordenada x del vector
    //@param y el valor de la coordenada y del vector
    //@param z el valor de la coordenada z del vector
    Katernion(float e, float x, float y, float z) : _w(e), _x(x), _y(y), _z(z) {};

    //@brief crea un quaternion a partir de un vector de rotaciones de Euler(en grados)
    //@param roll la rotacion en el eje x
    //@param pitch la rotacion en el eje y
    //@param yaw la rotacion en el eje z
    Katernion(float roll, float pitch, float yaw);


    inline Katernion operator*(const Katernion& other) 
    { 
        //esto es largo de cojones asiq vais a tener q confiar en mi
        return Katernion(_w * other._w - _x * other._x - _y * other._y - _z * other._z, //e
                         _w * other._x + _x * other._w + _y * other._z - _z * other._y, //x
                         _w * other._y + _y * other._w + _z * other._x - _x * other._z, //y
                         _w * other._z + _z * other._w + _x * other._y - _y * other._x);//z
    }

    //@brief convierte el quaternion en el quaternion inverso
    inline Katernion inverse() 
    {
        float normSq = _w * _w + _x * _x + _y * _y + _z * _z;
        if(normSq == 0)
            return Katernion(1, 0, 0, 0); // Evitar division por 0
        float invNorm = 1.0f / normSq;
        return Katernion(_w * invNorm, -_x * invNorm, -_y * invNorm, -_z * invNorm);   
    }



    inline float getW() const 
    { 
        return _w;
    }
    inline float getX() const 
    { 
        return _x;
    }
    inline float getY() const 
    { 
        return _y;
    }
    inline float getZ() const 
    { 
        return _z;
    }

    /**
    * @brief Devuelve un Vektor3 de angulos
    */
    vdk_Utils::Vektor3 toEuler();
    vdk_Utils::Vektor3 toEulerDegrees();

    // Multiplicar por vector3
    inline vdk_Utils::Vektor3 operator*(const vdk_Utils::Vektor3& v) 
    {
        Katernion vQuat(0, v.getX(), v.getY(), v.getZ());
        Katernion qInv = this->inverse(); // NO asumás unitario aquí
        Katernion result = (*this) * vQuat * qInv;

        return vdk_Utils::Vektor3(result._x, result._y, result._z);

       /* vdk_Utils::Vektor3 qv(_x, _y, _z);
        vdk_Utils::Vektor3 uv = qv.cross(v);
        vdk_Utils::Vektor3 uuv = qv.cross(uv);
        return v + (uv * 2 * _w) + (uuv * 2);*/
    }

private:
    float _w, _x, _y, _z;


};
};
#endif
