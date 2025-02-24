#pragma once

#ifndef COMPONENT_FACTORY_H
#define COMPONENT_FACTORY_H


#include <functional>
#include <string>
#include <unordered_map>
#include <type_traits>


#include "Defs.h"



namespace vdk_ec {



class Component;



VDK_API class ComponentFactory {

private:
    //maps de constructores y destructores
    static std::unordered_map<std::string, std::function<Component* ()>> constructorMap;
    
    static std::unordered_map<std::string, std::function<void(Component*)>> destructorMap;

public:

    //template para registrar componentes automaticamente, se usara en el init del game
    template <typename T>
    static void registerComponent() {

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
    static inline Component* createComponent(const std::string& typeName) {
        auto it = constructorMap.find(typeName);
        if (it != constructorMap.end()) {
            return it->second();
        }
        return nullptr;
    }

    //detruye un componente a partir de un string
    static inline void destroyComponent(const std::string& typeName, Component* obj) {
        auto it = destructorMap.find(typeName);
        if (it != destructorMap.end()) {
            it->second(obj);
        }
    }



};



}





#endif // !COMPONENT_FACTORY_H
