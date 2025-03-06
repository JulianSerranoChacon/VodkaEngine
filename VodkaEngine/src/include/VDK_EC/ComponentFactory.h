#pragma once

#ifndef COMPONENT_FACTORY_H
#define COMPONENT_FACTORY_H


#include <functional>
#include <string>
#include <unordered_map>
#include <type_traits>


#include "Defs.h"



namespace vdk_EC {



class Component;


/**
* @class ComponentFactory
* @brief clase para poder crear y destruir componentes
* 
* todos los componetes que se vayan a usar (tanto del motor como del juego) , deben registrarse en esta clase
* 
*/
VDK_API class ComponentFactory {

public:

    VDK_API ComponentFactory();
    VDK_API ~ComponentFactory();


private:
    //maps de constructores y destructores
    std::unordered_map<std::string, std::function<Component* ()>> constructorMap;
    
    std::unordered_map<std::string, std::function<void(Component*)>> destructorMap;

    //inicialiazado en el cpp
    static ComponentFactory* _instance;

public:

    //se implementa en en el cpp, para evitar problemas de simbolos entre dlls
    
    /**
    * @brief singleton de la clase 
    */
    VDK_API static ComponentFactory& Instance();

    //template para registrar componentes automaticamente, se usara en el init del game

    /**
    * @brief registra la constructora y destructora del componente 
    */
    template <typename T>
    void registerComponent() {

        //verificar que el tipo hereda de component
        static_assert(std::is_base_of<Component, T>::value,
            "T debe heredar de Component");
        

        constructorMap[typeid(T).name()] = []() -> Component* {
            return new T();
        };

        destructorMap[typeid(T).name()] = [](Component* obj) {
            delete static_cast<T*>(obj);
        };

    }

    //crea un componente a partir de un string
    inline Component* createComponent(const std::string& typeName) {
        auto it = constructorMap.find(typeName);
        if (it != constructorMap.end()) {
            return it->second();
        }
        return nullptr;
    }

    //detruye un componente a partir de un string
    inline void destroyComponent(const std::string& typeName, Component* obj) {
        auto it = destructorMap.find(typeName);
        if (it != destructorMap.end()) {
            it->second(obj);
        }
    }



};



}





#endif // !COMPONENT_FACTORY_H
