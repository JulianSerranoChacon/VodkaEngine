#pragma once

#ifndef COMPONENT_FACTORY_H
#define COMPONENT_FACTORY_H


#include <functional>
#include <string>
#include <unordered_map>
#include <type_traits>

#include "VDK_Utils/checkML.h"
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

private:

    //constructor y destructor privados, es singleton
    ComponentFactory() = default;
    ~ComponentFactory() = default;


    //maps de constructores y destructores
    std::unordered_map<std::string, std::function<Component* ()>> constructorMap;
    
    std::unordered_map<std::string, std::function<void(Component*)>> destructorMap;

    //inicialiazado en el cpp
    static ComponentFactory* _instance;

public:

    //se implementa en en el cpp, para evitar problemas de simbolos entre dlls
    
    /**
    * @brief devuelve la instancia del singleton, si no hay, devuelve nullptr
    */
    VDK_API static ComponentFactory* getInstance();

    /**
    * @brief crea la instancia y los recursos que necesite el singleton
    */
    VDK_API static void init();

    /**
   * @brief destruye la instancia y libera los recursos que se hayan usado
   */
    VDK_API static void close();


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

    /**
    * @brief quita del registro la constructora y destructora del componente
    */
    template <typename T>
    void unregisterComponent() {

        //verificar que el tipo hereda de component
        static_assert(std::is_base_of<Component, T>::value,
            "T debe heredar de Component");


        constructorMap.erase(typeid(T).name());
        destructorMap.erase(typeid(T).name());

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
