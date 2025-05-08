#pragma once

#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "Component.h"

#include <list>

#include "../VDK_Utils/Katernion.h"


namespace vdk_EC
{

class Scene;


VDK_API class Transform : public Component
{
public:
    /**
     * @brief consulta la posicion
     */
    VDK_API vdk_Utils::Vektor3 getAbsolutePosition();
    /**
     * @brief consulta la posici�n relativa al padre
     */
    VDK_API inline const vdk_Utils::Vektor3& getRelativePosition() const
    { 
        return _position;
    }

    /**
     * @brief asigna una posicion global en el mundo
     */
    VDK_API void setAbsolutePosition(const vdk_Utils::Vektor3& p);

    /**
     * @brief asigna una posicion relativa al padre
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
     * @brief consulta la rotacion
     */
    VDK_API vdk_Utils::Katernion getAbsoluteRotation();
    /**
     * @brief consulta la rotacion relativa al padre
     */
    VDK_API inline vdk_Utils::Katernion& getRelativeRotation() 
    {
        return _rotation;
    }

    /**
     * @brief asigna una rotacion absoluta
     */
    VDK_API void setAbsoluteRotation(vdk_Utils::Katernion);

    /**
     * @brief asigna una rotacion relativa al padre
     */
    VDK_API inline void setRelativeRotation(vdk_Utils::Katernion r) 
    { 
        _rotation = r; 
    }

    
    //@brief Apunta hacia la direccion pasada como argumento
    VDK_API void lookAt(const vdk_Utils::Vektor3 pos);

    VDK_API vdk_Utils::Vektor3 forward();

    VDK_API vdk_Utils::Vektor3 up();

    VDK_API vdk_Utils::Vektor3 right();


    /**
     * @brief a�ade al gameObject como hijo, pero solo si tiene transform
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

    VDK_API  void onEnable() override { };

    VDK_API void onDestroy() override;

    VDK_API void awake() override;

    VDK_API Component* clone() const override { return new Transform(*this); }

    template<typename T>
    VDK_API T* getComponentOnChildren();

protected:

    VDK_API void initSerializedFields(std::unordered_map<std::string, vdk_EC::SerializedObject> const &map) override;



private:
    Transform *_parent = nullptr;
    std::list<Transform *> _children;


    vdk_Utils::Vektor3 _position;
    vdk_Utils::Vektor3 _scale;
    vdk_Utils::Katernion _rotation;


    std::list<int> _initializeChildrenList;
    /**
     * @brief activa o desactiva a sus hijos en la jerarqu�a
     */
    VDK_API void setActiveAllChildren(bool active);
    /**
     * @brief asigna a su padre. Se llama desde setChildren, y no se puede llamar desde fuera.
     */
    VDK_API inline void setParent(Transform *t) { _parent = t; };

    //este metodo asume que la posicion rotacion etc es relativa al padre
    //y por eso no depende de que las posiciones estén inicializadas
    //y se puede llamar desde el initializeSerializedFields
    void addInitialChild(GameObject* c);

public:
    friend Scene;

};


template<typename T>
inline VDK_API T* Transform::getComponentOnChildren()
{
    std::list<Transform*>::iterator it;
    for (it = _children.begin(); it != _children.end(); ++it)
    {
        if ((*it)->hasComponent<T>())
        {
            return (*it)->getComponent<T>();
        }
    }

    return nullptr;
}

} // namespace vdk_EC
#endif
