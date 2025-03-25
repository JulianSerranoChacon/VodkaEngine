#include "Vektor.h"
//#include <CEGUI/CEGUI.h>
#include <OgreVector.h>
//#include <PxPhysicsAPI.h>
#include <fmod.hpp>
#include <foundation/PxVec3.h>

#include <cmath>


namespace vdk_Utils
{
// Constructores y destructores
Vektor3::Vektor3() : _x(0), _y(0), _z(0)
{
}

Vektor3::Vektor3(float x, float y, float z) : _x(x), _y(y), _z(z)
{
}

Vektor3::~Vektor3()
{
}

// Getters
float Vektor3::getX() const
{
    return _x;
}

float Vektor3::getY() const
{
    return _y;
}

float Vektor3::getZ() const
{
    return _z;
}

// Setters
void Vektor3::setX(float x)
{
    _x = x;
}

void Vektor3::setY(float y)
{
    _y = y;
}

void Vektor3::setZ(float z)
{
    _z = z;
}

// Métodos
float Vektor3::magnitude() const
{
    return std::sqrt(_x * _x + _y * _y + _z * _z);
}

float Vektor3::dot(const Vektor3 &other) const
{
    return _x * other._x + _y * other._y + _z * other._z;
}

float Vektor3::normalize()
{
    float mag = magnitude();
    if(mag > 0)
    {
        _x /= mag;
        _y /= mag;
        _z /= mag;
    }
    return mag;
}

Vektor3 Vektor3::cross(const Vektor3 &other) const
{
    return Vektor3(_y * other._z - _z * other._y, _z * other._x - _x * other._z,
                   _x * other._y - _y * other._x);
}


double Vektor3::angle(const Vektor3 &other) const
{
    float dotProduct = dot(other);
    float magnitudes = magnitude() * other.magnitude();
    return std::acos(dotProduct / magnitudes) * (180.0 / M_PI);
}

Vektor3 Vektor3::lerp(const Vektor3 &finalVector, float timeStep) const
{
    return Vektor3(_x + (finalVector._x - _x) * timeStep, _y + (finalVector._y - _y) * timeStep,
                   _z + (finalVector._z - _z) * timeStep);
}

Vektor3 Vektor3::perpendicular(const Vektor3 &other) const
{
    return cross(other);
}

Vektor3 &Vektor3::operator=(const Vektor3 &other)
{
    _x = other.getX();
    _y = other.getY();
    _z = other.getZ();

    return *this;


}

Vektor3 &Vektor3::operator=(const Ogre::Vector3 &other)
{
    _x = other.x;
    _y = other.y;
    _z = other.z;
    return *this;
}
//
//Vektor3 &Vektor3::operator=(const CEGUI::Vector3 &other)
//{
//    _x = other.d_x;
//    _y = other.d_y;
//    _z = other.d_z;
//    return *this;
//}

Vektor3 &Vektor3::operator=(const FMOD_VECTOR &other)
{
    _x = other.x;
    _y = other.y;
    _z = other.z;
    return *this;
}

Vektor3 &Vektor3::operator=(const physx::PxVec3 &other)
{
    _x = other.x;
    _y = other.y;
    _z = other.z;
    return *this;
}

Vektor3 Vektor3::operator+(const Vektor3 &other) const
{
    return Vektor3(_x + other._x, _y + other._y, _z + other._z);
}

Vektor3 Vektor3::operator+(const Ogre::Vector3 &other) const
{
    return Vektor3(_x + other.x, _y +other.y, _z+other.z);
}

Vektor3 Vektor3::operator+(const FMOD_VECTOR &other) const
{
    return Vektor3(_x + other.x, _y + other.y, _z + other.z);
}

Vektor3 Vektor3::operator+(const physx::PxVec3 &other) const
{
    return Vektor3(_x + other.x, _y + other.y, _z + other.z);
}

Vektor3 Vektor3::operator-(const Vektor3 &other) const
{
    return Vektor3(_x - other._x, _y - other._y, _z - other._z);
}

Vektor3 Vektor3::operator-(const Ogre::Vector3 &other) const
{
    return Vektor3(_x - other.x, _y - other.y, _z - other.z);
}

Vektor3 Vektor3::operator-(const FMOD_VECTOR &other) const
{
    return Vektor3(_x - other.x, _y - other.y, _z - other.z);
}

Vektor3 Vektor3::operator-(const physx::PxVec3 &other) const
{
    return Vektor3(_x - other.x, _y - other.y, _z - other.z);
}

Vektor3 Vektor3::operator*(float scalar) const
{
    return Vektor3(_x * scalar, _y * scalar, _z * scalar);
}

Vektor3 Vektor3::operator/(float scalar) const
{
    return Vektor3(_x / scalar, _y / scalar, _z / scalar);
}

bool Vektor3::operator==(const Vektor3 &other) const
{
    return _x == other._x && _y == other._y && _z == other._z;
}

bool Vektor3::operator!=(const Vektor3 &other) const
{
    return !(*this == other);
}

Vektor3 Vektor3::operator*(const Vektor3 &other) const
{
    return Vektor3(_y* other._z - _z*other._y, -_x*other._z - _z*other._x, _x*other._y - _y*other._x);
}

Vektor3 Vektor3::operator*(const Ogre::Vector3 &other) const
{
    return Vektor3(_y * other.z - _z * other.y, -_x * other.z - _z * other.x, _x * other.y - _y * other.x);
}

Vektor3 Vektor3::operator*(const FMOD_VECTOR &other) const
{
    return Vektor3(_y * other.z - _z * other.y, -_x * other.z - _z * other.x,_x * other.y - _y * other.x);
}

} // namespace vdk_Utils
