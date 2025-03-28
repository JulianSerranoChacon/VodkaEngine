#pragma once

#ifndef VEKTOR_H
#define VEKTOR_H
#define _USE_MATH_DEFINES


/*
Lista de includes necesarios para no crear dependencias 
en VDK_EC, VDK_Physics y demas modulos 
(se crea una depencencia al usar el vector ya que se necesita codigo de Ogre y de Physx)


------OGRE------

OgreMath
OgreVector
OgreQuaternion

OgrePrerequisites
OgrePlatform
OgreHeaderPrefix

OgreConfig
OgreExports
OgreBuildSettings

------PHYSX------


PxVec3
PxMath
PxConstructor
PxPreprocessor

*/


namespace vdk_Utils
{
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


        #pragma region getters y setters
        // @brief Obtiene el valor de x.
        inline float getX() const 
        { 
            return _x; 
        }
        // @brief Obtiene el valor de y.
        inline float getY() const 
        { 
            return _y; 
        }
        // @brief Obtiene el valor de z.
        inline float getZ() const 
        { 
            return _z; 
        }
        // @brief Establece el valor de x.
        // @param x Valor de x.
        inline void setX(float x) 
        { 
            _x = x; 
        }
        // @brief Establece el valor de y.
        // @param y Valor de y.
        inline void setY(float y) 
        { 
            _y = y; 
        }
        // @brief Establece el valor de z.
        // @param z Valor de z.
        inline void setZ(float z) 
        {
            _z = z; 
        }   
        #pragma endregion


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
        //@brief Obtiene el angulo entre dos vectores, en grados.
        //@param other Vector con el que se va a obtener el angulo.
        double angle(const Vektor3 &other) const;
        Vektor3 lerp(const Vektor3 &finalVector, float timeStep) const;      
        //@brief Obtiene el vector interpolado entre dos vectores en un paso determinado de tiempo.
        //@param startVector Vector inicial.
        //@param finalVector Vector final.
        //@param timeStep Paso de tiempo.
        Vektor3 lerp(const Vektor3 &startVector, const Vektor3 &finalVector, float timeStep) const{} //POR IMPLEMENTAR
        //@brief Rota el vector alrededor de un eje en un angulo determinado, en grados.
        //@param axis Eje con el que se va a rotar el vector.
        //@param angle Ángulo de rotación.
        Vektor3 rotate(const Vektor3 &axis, double angle) const{} // POR IMPLENTAR
        //@brief Rota el vector alrededor de un punto en un eje en un angulo determinado, en grados.
        //@param point Punto alrededor del cual se va a rotar el vector.
        //@param axis Eje con el que se va a rotar el vector.
        //@param angle Angulo de rotación.
        Vektor3 rotateAround(const Vektor3 &point, const Vektor3 &axis, double angle) const {} // POR IMPLEMENTAR
        //@brief Obtiene el vector perpendicular a dos vectores.
        //@param other Vector con el que se va a obtener el vector perpendicular.
        Vektor3 perpendicular(const Vektor3 &other) const;


        /*inline Ogre::Vector3 toOgreVec() const
        {   
            return Ogre::Vector3(_x, _y, _z);
        }*/

        /*inline physx::PxVec3 toPhysixVec() const 
        { 
            return physx::PxVec3(_x, _y, _z); 
        
        }*/

        // Operadores

        // @brief Operador de asignacion de vectores.
        inline Vektor3 &operator=(const Vektor3 &other)
        {
            _x = other.getX();
            _y = other.getY();
            _z = other.getZ();

            return *this;
        }


        // @brief Operador de suma de vectores.
        inline Vektor3 operator+(const Vektor3 &other) const
        {
            return Vektor3(_x + other._x, _y + other._y, _z + other._z);
        }

        // @brief Operador de resta de vectores.
        inline Vektor3 operator-(const Vektor3 &other) const
        {
            return Vektor3(_x - other._x, _y - other._y, _z - other._z);
        }

        #pragma region operadores de multiplicacion
        // @brief Operador de multiplicación de vectores.
        inline Vektor3 operator*(const Vektor3 &other) const
        {
            return Vektor3(_y * other._z - _z * other._y, -_x * other._z - _z * other._x,
                           _x * other._y - _y * other._x);
        }

        // @brief Operador de multiplicación de un vector por un escalar.
        inline Vektor3 operator*(float scalar) const
        {
            return Vektor3(_x * scalar, _y * scalar, _z * scalar);
        }
        // @brief Operador de división de un vector por un escalar.
        #pragma endregion
        Vektor3 operator/(float scalar) const
        {
            return Vektor3(_x / scalar, _y / scalar, _z / scalar);
        }

        // @brief Operador de igualdad de vectores.
        inline bool operator==(const Vektor3 &other) const
        {
            return _x == other._x && _y == other._y && _z == other._z;
        }
        // @brief Operador de desigualdad de vectores.
        inline bool operator!=(const Vektor3 &other) const { return !(*this == other); }



    private:
        float _x;
        float _y;
        float _z;
    };
} // namespace vdk_Utils
#endif