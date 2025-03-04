#pragma once

#define _USE_MATH_DEFINES


// Predefinición de clases de vectores de ogre, cegui, fmod y physX
namespace Ogre
{
class Vector3;
class Quaternion;
}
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
    //Declaración de clases de vectores de ogre y physX

    class Vektor3
    {
    public:
        // Constructores y destructores

        //@brief Constructor por defecto de Vektor3. 
        // Inicializa los valores de x, y, z a 0.
        Vektor3();

        //@brief Constructor de Vektor3.
        // Inicializa los valores de x, y, z a los valores pasados como argumento.
        //@param x Valor de x.
        //@param y Valor de y.
        //@param z Valor de z.
        Vektor3(float x, float y, float z);

        //@brief Destructor de Vektor3.
        ~Vektor3();


        // Getters y Setters

        // @brief Obtiene el valor de x.
        float getX() const;
        // @brief Obtiene el valor de y.
        float getY() const;
        // @brief Obtiene el valor de z.
        float getZ() const;
        // @brief Establece el valor de x.
        // @param x Valor de x.
        void setX(float x);
        // @brief Establece el valor de y.
        // @param y Valor de y.
        void setY(float y);
        // @brief Establece el valor de z.
        // @param z Valor de z.
        void setZ(float z);     


        // Metodos
        
        //@brief Obtiene la magnitud del vector.
        float magnitude() const;
        //@brief Obtiene el producto punto entre dos vectores.
        //@param other Vector con el que se va a realizar el producto punto.
        float dot(const Vektor3 &other) const;
        //@brief Normaliza el vector.
        float normalize();    
        //@brief Obtiene el producto cruz entre dos vectores.
        //@param other Vector con el que se va a realizar el producto cruz.
        Vektor3 cross(const Vektor3 &other) const;
        //@brief Obtiene el producto cruz entre dos vectores.
        //@param other Vector con el que se va a realizar el producto cruz.
        //@param normal Vector normal.
        Vektor3 cross(const Vektor3 &other, const Vektor3 &normal) const;
        //@brief Obtiene el ángulo entre dos vectores, en grados.
        //@param other Vector con el que se va a obtener el ángulo.
        double angle(const Vektor3 &other) const;
        //@brief Obtiene el ángulo entre dos vectores, en grados.
        //@param other Vector con el que se va a obtener el ángulo.
        //@param normal Vector normal.
        double angle(const Vektor3 &other, const Vektor3 &normal) const;
        //@brief Obtiene el ángulo de un eje entre dos vectores, en grados.
        //@param other Vector con el que se va a obtener el ángulo.
        //@param normal Vector normal.
        //@param axis Eje con el que se va a obtener el ángulo.
        double angle(const Vektor3 &other, const Vektor3 &normal, const Vektor3 &axis) const;
        //@brief Obtiene el vector interpolado entre dos vectores en un paso determinado de tiempo.
        //@param finalVector Vector final.
        //@param timeStep Paso de tiempo.
        Vektor3 lerp(const Vektor3 &finalVector, float timeStep) const;      
        //@brief Obtiene el vector interpolado entre dos vectores en un paso determinado de tiempo.
        //@param startVector Vector inicial.
        //@param finalVector Vector final.
        //@param timeStep Paso de tiempo.
        Vektor3 lerp(const Vektor3 &startVector, const Vektor3 &finalVector, float timeStep) const;
        //@brief Rota el vector alrededor de un eje en un ángulo determinado, en grados.
        //@param axis Eje con el que se va a rotar el vector.
        //@param angle Ángulo de rotación.
        Vektor3 rotate(const Vektor3 &axis, double angle) const;
        //@brief Rota el vector alrededor de un punto en un eje en un ángulo determinado, en grados.
        //@param point Punto alrededor del cual se va a rotar el vector.
        //@param axis Eje con el que se va a rotar el vector.
        //@param angle Ángulo de rotación.
        Vektor3 rotateAround(const Vektor3 &point, const Vektor3 &axis, double angle) const;
        //@brief Obtiene el vector perpendicular a dos vectores.
        //@param other Vector con el que se va a obtener el vector perpendicular.
        Vektor3 perpendicular(const Vektor3 &other) const;

        // Operadores

        // @brief Operador de asignación de vectores.
        Vektor3 &operator=(const Vektor3 &other);
        Vektor3 &operator=(const Ogre::Vector3 &other);
        Vektor3 &operator=(const CEGUI::Vector3 &other);
        Vektor3 &operator=(const FMOD_VECTOR &other);
        Vektor3 &operator=(const PxVec3::PxVec3 &other);

        // @brief Operador de suma de vectores.
        Vektor3 operator+(const Vektor3 &other) const;
        Vektor3 operator+(const Ogre::Vector3 &other) const;
        Vektor3 operator+(const CEGUI::Vector3 &other) const;
        Vektor3 operator+(const FMOD_VECTOR &other) const;
        Vektor3 operator+(const PxVec3::PxVec3 &other) const;

        // @brief Operador de resta de vectores.
        Vektor3 operator-(const Vektor3 &other) const;
        Vektor3 operator-(const Ogre::Vector3 &other) const;
        Vektor3 operator-(const CEGUI::Vector3 &other) const;
        Vektor3 operator-(const FMOD_VECTOR &other) const;
        Vektor3 operator-(const PxVec3::PxVec3 &other) const;

        // @brief Operador de multiplicación de vectores.
        Vektor3 operator*(const Vektor3 &other) const;
        Vektor3 operator*(const Ogre::Vector3 &other) const;
        Vektor3 operator*(const CEGUI::Vector3 &other) const;
        Vektor3 operator*(const FMOD_VECTOR &other) const;

        // @brief Operador de división de vectores.
        Vektor3 operator/(const Vektor3 &other) const;
        Vektor3 operator/(const Ogre::Vector3 &other) const;
        Vektor3 operator/(const CEGUI::Vector3 &other) const;
        Vektor3 operator/(const FMOD_VECTOR &other) const;
        Vektor3 operator/(const PxVec3::PxVec3 &other) const;

        // @brief Operador de multiplicación de un vector por un escalar.
        Vektor3 operator*(float scalar) const;
        // @brief Operador de división de un vector por un escalar.
        Vektor3 operator/(float scalar) const;

        // @brief Operador de igualdad de vectores.
        bool operator==(const Vektor3 &other) const;
        // @brief Operador de desigualdad de vectores.
        bool operator!=(const Vektor3 &other) const;



    private:
        float _x;
        float _y;
        float _z;
    };
} // namespace vdk_Utils