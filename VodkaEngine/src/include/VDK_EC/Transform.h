#pragma once

#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "Component.h"
#include "Defs.h"

#include <vector> //podemos cambiarlo por otra cosa, pero por ahora eso
#include<list>
namespace vdk_EC
{
VDK_API class Transform : public Component
{
public:
    /**
     * @brief consulta la posicion
     */
    inline std::vector<float> getPosition() { return position;
    }

    /**
     * @brief consulta la escala (en los tres ejes)
     */
    inline std::vector<float> getScale() { return scale;
    }

    /**
     * @brief consulta la rotación
     */
    inline std::vector<float> getRotation() { return rotation; 
    }

    /**
     * @brief añade al gameObject como hijo, pero solo si tiene transform
     */
    void setChildren(GameObject *g);
    /**
     * @brief quita al gameObject de la lista de hijos, pero no borra la instancia. Si no encuentra al hijo, devuelve false.
     */
    bool deleteChildren(GameObject *g);

    /**
     * @brief devuelve un puntero a la instancia del padre
     */
    inline GameObject* getParent() { return parent; }


protected:
    Transform(std::vector<float> &pos)
        : position(pos) {}; // Etc etc en cuanto haya vector será pos = vector(0), scale = vector(1)
                            // y los cuaterniones nada


private:
    GameObject *parent = nullptr;
    std::list<GameObject *> children;

    //por ahora los vectores son vectores literal. cuando esten bien los comento bien
    std::vector<float> position = std::vector<float>(3, 0);
    std::vector<float> scale = std::vector<float>(3, 1);
    //me voy a cagar encima proximamente
    std::vector<float> rotation;


    VDK_API void setActiveAllChildren(bool active);
    /**
     * @brief asigna a su padre. Se llama desde setChildren, y no se puede llamar desde fuera.
     */
    inline void setParent(GameObject *g);


public:
    //para que GameObject pueda acceder a métodos privados
    friend class GameObject;
};


} // namespace vdk_EC
#endif
