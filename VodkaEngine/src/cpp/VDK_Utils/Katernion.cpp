#include "Katernion.h"
#include "Vektor.h"
#include <cmath>

namespace vdk_Utils
{
Katernion::Katernion(float e, vdk_Utils::Vektor3 vec): _w(e)
{
    _x = vec.getX();
    _y = vec.getY();
    _z = vec.getZ();
}

Katernion::Katernion(float roll, float pitch, float yaw)
{
    const double DEG_TO_RAD = M_PI / 180.0;
    roll *= DEG_TO_RAD;
    pitch *= DEG_TO_RAD;
    yaw *= DEG_TO_RAD; 


    double cr = cos(roll * 0.5);
    double sr = sin(roll * 0.5);
    double cp = cos(pitch * 0.5);
    double sp = sin(pitch * 0.5);
    double cy = cos(yaw * 0.5);
    double sy = sin(yaw * 0.5);

    _w = cr * cp * cy + sr * sp * sy;
    _x = sr * cp * cy - cr * sp * sy;
    _y = cr * sp * cy + sr * cp * sy;
    _z = cr * cp * sy - sr * sp * cy;
}

vdk_Utils::Vektor3 Katernion::toEuler()
{
    vdk_Utils::Vektor3 euler;

    double sin = 2 * (_w * _x + _y * _z);
    double cos = 1 - 2 * (_w * _x + _y * _z);
    euler.setX(atan2(sin, cos));

    /*sin = sqrt(1 + 2 * (_w * _y + _x * _z));
    cos = sqrt(1 - 2 * (_w * _y + _x * _z));
    euler.setY((2 * atan2(sin, cos) - M_PI / 2)* 180.0 / M_PI);*/

    //para evitar gimbal lock
    sin = 2 * (_w * _y - _z * _x);
    if (abs(sin) >= 1)
        euler.setY((copysign(M_PI / 2, sin))); // use 90° if out of range
    else
        euler.setY(asin(sin));

    sin = 2 * (_w * _z + _y * _x);
    cos = 1 - 2 * (_w * _z + _y * _x);
    euler.setZ(atan2(sin, cos));

    return euler;
}

vdk_Utils::Vektor3 Katernion::toEulerDegrees()
{
    vdk_Utils::Vektor3 euler;

    double sin = 2 * (_w * _x + _y * _z);
    double cos = 1 - 2 * (_w * _x + _y * _z);
    euler.setX(atan2(sin, cos) * 180.0 / M_PI);


    sin = 2 * (_w * _y - _z * _x);
    //para evitar gimbal lock
    if (abs(sin) >= 1)
        euler.setY((copysign(M_PI / 2, sin)) * 180.0 / M_PI); // use 90° if out of range
    else
        euler.setY(asin(sin) * 180.0 / M_PI);


    sin = 2 * (_w * _z + _y * _x);
    cos = 1 - 2 * (_w * _z + _y * _x);
    euler.setZ(atan2(sin, cos) * 180.0 / M_PI);

    return euler;
}


}


