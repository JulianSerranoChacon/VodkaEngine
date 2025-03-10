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
    inline std::vector<float> getAbsolutePosition();
    /**
     * @brief consulta la posición relativa al padre
     */
    inline std::vector<float> getRelativePosition(){ return _position;
    }

    /**
     * @brief asigna una posición global en el mundo
     */
    inline void setAbsolutePosition(std::vector<float> p);

    /**
     * @brief asigna una posición relativa al padre
     */
    inline void setRelativePosition(std::vector<float> p) { _position = p; }

    /**
     * @brief consulta la escala (en los tres ejes)
     */
    inline std::vector<float> getAbsoluteScale();
    /**
     * @brief consulta la escala realtiva al padre
     */
    inline std::vector<float> getRelativeScale(){ return _scale;
    }

    /**
     * @brief asigna una escala absoluta
     */
    inline void setAbsoluteScale(std::vector<float> s);

    /**
     * @brief asigna una escala relativa al padre
     */
    inline void setRelativeScale(std::vector<float> s) { _scale = s; }

    /**
     * @brief consulta la rotación
     */
    inline std::vector<float> getAbsoluteRotation();
    /**
     * @brief consulta la rotación relativa al padre
     */
    inline std::vector<float> getRelativeRotation(){
        return _rotation;
    }

    /**
     * @brief asigna una rotación absoluta
     */
    inline void setAbsoluteRotation(std::vector<float> e);

    /**
     * @brief asigna una rotación relativa al padre
     */
    inline void setRelativeRotation(std::vector<float> r) { _rotation = r; }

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
    inline Transform* getParent() { return _parent; }


protected:
    Transform(std::vector<float> &pos)
        : _position(pos) {}; // Etc etc en cuanto haya vector será pos = vector(0), scale = vector(1)
                            // y los cuaterniones nada


private:
    Transform *_parent = nullptr;
    std::list<Transform *> _children;

    //por ahora los vectores son vectores literal. cuando esten bien los comento bien
    std::vector<float> _position = std::vector<float>(3, 0);
    std::vector<float> _scale = std::vector<float>(3, 1);
    //me voy a cagar encima proximamente
    std::vector<float> _rotation;


    VDK_API void setActiveAllChildren(bool active);
    /**
     * @brief asigna a su padre. Se llama desde setChildren, y no se puede llamar desde fuera.
     */
    inline void setParent(Transform *t);


public:
    //para que GameObject pueda acceder a métodos privados
    friend class GameObject;
};


} // namespace vdk_EC
#endif
