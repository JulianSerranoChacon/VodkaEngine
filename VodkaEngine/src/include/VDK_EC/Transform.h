#pragma once

#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "Component.h"
#include "Defs.h"

#include <vector> //podemos cambiarlo por otra cosa, pero por ahora eso
#include<list>

#include "../VDK_Utils/Vektor.h"
#include "../VDK_Utils/Katernion.h"


namespace vdk_EC
{
VDK_API class Transform : public Component
{
public:
    /**
     * @brief consulta la posicion
     */
    VDK_API vdk_Utils::Vektor3 getAbsolutePosition();
    /**
     * @brief consulta la posición relativa al padre
     */
    VDK_API inline const vdk_Utils::Vektor3& getRelativePosition() const
    { 
        return _position;
    }

    /**
     * @brief asigna una posición global en el mundo
     */
    VDK_API void setAbsolutePosition(const vdk_Utils::Vektor3& p);

    /**
     * @brief asigna una posición relativa al padre
     */
    VDK_API inline void setRelativePosition(const vdk_Utils::Vektor3& p) 
    { 
        _position = p; 
    }

    /**
     * @brief consulta la escala (en los tres ejes)
     */
    VDK_API vdk_Utils::Vektor3 getAbsoluteScale();

    /**
     * @brief consulta la escala realtiva al padre
     */
    VDK_API inline const vdk_Utils::Vektor3 &getRelativeScale() const
    {
        return _scale;
    }

    /**
     * @brief asigna una escala absoluta
     */
    VDK_API void setAbsoluteScale(const vdk_Utils::Vektor3& s);

    /**
     * @brief asigna una escala relativa al padre
     */
    VDK_API inline void setRelativeScale(const vdk_Utils::Vektor3& s) 
    { 
        _scale = s; 
    }

    /**
     * @brief consulta la rotación
     */
    VDK_API inline vdk_Utils::Katernion getAbsoluteRotation();
    /**
     * @brief consulta la rotación relativa al padre
     */
    VDK_API inline const vdk_Utils::Katernion& getRelativeRotation() 
    {
        return _rotation;
    }

    /**
     * @brief asigna una rotación absoluta
     */
    VDK_API void setAbsoluteRotation(vdk_Utils::Katernion&);

    /**
     * @brief asigna una rotación relativa al padre
     */
    VDK_API inline void setRelativeRotation(const vdk_Utils::Katernion& r) 
    { 
        _rotation = r; 
    }

    /**
     * @brief añade al gameObject como hijo, pero solo si tiene transform
     */
    VDK_API void addChild(GameObject *g);
    /**
     * @brief quita al gameObject de la lista de hijos, pero no borra la instancia. Si no encuentra al hijo, devuelve false.
     */
    VDK_API bool derregisterChild(GameObject *g);

    /**
     * @brief devuelve un puntero a la instancia del padre
     */
    VDK_API inline Transform *getParent() { return _parent; }

    VDK_API  void onDisable() override { setActiveAllChildren(false); };

    VDK_API  void onEnable() { };

    VDK_API void onDestroy() override;


protected:
    VDK_API Transform(vdk_Utils::Vektor3 &pos)
        : _position(pos.getX(), pos.getY(), pos.getZ()) {}; // Etc etc en cuanto haya vector será pos = vector(0), scale = vector(1)
                            // y los cuaterniones nada


private:
    Transform *_parent = nullptr;
    std::list<Transform *> _children;


    vdk_Utils::Vektor3 _position;
    vdk_Utils::Vektor3 _scale;
    vdk_Utils::Katernion _rotation;


    /**
     * @brief activa o desactiva a sus hijos en la jerarquía
     */
    VDK_API void setActiveAllChildren(bool active);
    /**
     * @brief asigna a su padre. Se llama desde setChildren, y no se puede llamar desde fuera.
     */
    VDK_API inline void setParent(Transform *t) { _parent = t; };

    /**
     * @brief borra todos sus hijos
     */
};


} // namespace vdk_EC
#endif
