#pragma once

#define _USE_MATH_DEFINES

#include <type_traits>

// Predefinición de clases de vectores de ogre, cegui, fmod y physX
namespace Ogre
{
class Vector3;
class Quaternion;
} // namespace Ogre

namespace CEGUI
{
class Vector3;
}
class FMOD_VECTOR;

namespace PxVec3
{
class PxVec3;
}

namespace vdk_Utils
{
class Vektor3
{
public:
    // Constructores y destructores

    //@brief Constructor por defecto de Vektor3.
    // Inicializa los valores de x, y, z a 0.
    constexpr Vektor3() : _x(0), _y(0), _z(0) {}

    //@brief Constructor de Vektor3.
    // Inicializa los valores de x, y, z a los valores pasados como argumento.
    //@param x Valor de x.
    //@param y Valor de y.
    //@param z Valor de z.
    constexpr Vektor3(float x, float y, float z) : _x(x), _y(y), _z(z) {}

    //@brief Destructor de Vektor3.
    ~Vektor3() = default;

    // Getters y Setters

    //@brief Obtiene el valor de x.
    constexpr float getX() const { return _x; }

    //@brief Obtiene el valor de y.
    constexpr float getY() const { return _y; }

    //@brief Obtiene el valor de z.
    constexpr float getZ() const { return _z; }

    //@brief Establece el valor de x.
    void setX(float x) { _x = x; }

    //@brief Establece el valor de y.
    void setY(float y) { _y = y; }

    //@brief Establece el valor de z.
    void setZ(float z) { _z = z; }

    // Métodos

    //@brief Obtiene la magnitud del vector.
    float magnitude() const;
    //@brief Obtiene el producto punto entre dos vectores.
    float dot(const Vektor3 &other) const;
    //@brief Normaliza el vector.
    float normalize();
    //@brief Obtiene el producto cruz entre dos vectores.
    Vektor3 cross(const Vektor3 &other) const;
    Vektor3 cross(const Vektor3 &other, const Vektor3 &normal) const;
    double angle(const Vektor3 &other) const;
    double angle(const Vektor3 &other, const Vektor3 &normal) const;
    double angle(const Vektor3 &other, const Vektor3 &normal, const Vektor3 &axis) const;
    Vektor3 lerp(const Vektor3 &finalVector, float timeStep) const;
    Vektor3 lerp(const Vektor3 &startVector, const Vektor3 &finalVector, float timeStep) const;
    Vektor3 rotate(const Vektor3 &axis, double angle) const;
    Vektor3 rotateAround(const Vektor3 &point, const Vektor3 &axis, double angle) const;
    Vektor3 perpendicular(const Vektor3 &other) const;

    // Operadores

    //@brief Operador de asignación de un vector a otro.
    template <typename T, typename = std::enable_if_t<!std::is_same_v<T, float>>>
    Vektor3 &operator=(const T &other);

    //@brief Operador de suma de dos vectores.
    template <typename T, typename = std::enable_if_t<!std::is_same_v<T, float>>>
    constexpr Vektor3 operator+(const T &other) const;
    template <typename T, typename = std::enable_if_t<!std::is_same_v<T, float>>>
    Vektor3 &operator+=(const T &other);

    //@brief Operador de resta de dos vectores.
    template <typename T, typename = std::enable_if_t<!std::is_same_v<T, float>>>
    constexpr Vektor3 operator-(const T &other) const;
    template <typename T, typename = std::enable_if_t<!std::is_same_v<T, float>>>
    Vektor3 &operator-=(const T &other);

    //@brief Operador de multiplicación de dos vectores.
    template <typename T, typename = std::enable_if_t<!std::is_same_v<T, float>>>
    constexpr Vektor3 operator*(const T &other) const;
    template <typename T, typename = std::enable_if_t<!std::is_same_v<T, float>>>
    Vektor3 &operator*=(const T &other);

    //@brief Operador de división de dos vectores.
    template <typename T, typename = std::enable_if_t<!std::is_same_v<T, float>>>
    constexpr Vektor3 operator/(const T &other) const;
    template <typename T, typename = std::enable_if_t<!std::is_same_v<T, float>>>
    Vektor3 &operator/=(const T &other);

    //@brief Operador de multiplicación de un vector por un escalar.
    constexpr Vektor3 operator*(float scalar) const;
    //@brief Operador de división de un vector por un escalar.
    constexpr Vektor3 operator/(float scalar) const;

    //@brief Operador de igualdad de vectores.
    constexpr bool operator==(const Vektor3 &other) const;
    //@brief Operador de desigualdad de vectores.
    constexpr bool operator!=(const Vektor3 &other) const;

private:
    float _x, _y, _z;
};
} // namespace vdk_Utils
