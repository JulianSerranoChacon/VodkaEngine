Scene = {

    GameObjects = {

        {

            name = "GameObjectX",
            isActive = true,
            id = 0, --Identificador unico entidad
    
            Components = {
                {
                    className = "class vdk_EC::Transform",
                    isEnable = true,
                    id = 0,
                    initializationVariables = {
                        { name = "position", value = {0, 1000.0, 0}, type0 = "vector", type1= "float" }
                    }
                },
                {
    
                    className = "class vdk_EC::MyComponent",
                    isEnable = true,
                    id = 1, --Identificador unico componente
    
                    initializationVariables = {
    
                        float = {name = "velocity", value = 22.432, type0 = "float" },
                        string = {name = "name", value = "nombreCosa", type0 = "string"},
                        bool = {name = "isReady", value = false, type0 = "bool"},
                        int = {name = "jumpForce", value = 3, type0 = "int"},
                        vector = {name = "position", value = {12, 45, 67}, type0 = "vector", type1 = "int"},
                        vector2 = {name = "test", value = {{4, 6, 7}, {5, 7}, {67}}, type0 = "vector", type1 = "vector", type2 = "int"},
                        map = {name = "mapTest", value = {{name = "As", value = 7}, {name = "Bs", value = 8}}, type0 = "map", type1 = "int"},
                        struct = {name = "characteristics", value = { {name = "high", value = 5, type0 = "int"},{name = "armPosition", value = {4, 6, 7}, type0 = "vector", type1 = "int"}}, type0 = "struct"}
    
                    }
    
                },
                {
                    className = "class vdk_physics::Collider",
                    isEnable = true,
                    id = 2, --Identificador unico componente
    
                    initializationVariables = {
                        trigger = {name = "isTrigger", value = false, type0 = "bool"},

                        shape = {
                            name = "shapeData", 
                            value = { 
                                {name = "type", value = 0, type0 = "int"},
                                {name = "hx", value = 0.5, type0 = "float"},
                                {name = "hy", value = 0.5, type0 = "float"},
                                {name = "hz", value = 0.5, type0 = "float"}
                            }, 
                            type0 = "struct"
                        },                        
                        
                        material ={
                            name = "materialData", 
                            value = { 
                                {name = "staticFriction", value = 1, type0 = "float"},
                                {name = "dynamicFriction", value = 1, type0 = "float"},
                                {name = "restitution", value = 0, type0 = "float"}
                            }, 
                            type0 = "struct"
                        },
                        int = {name = "collisionLayer", value = 7, type0 = "int"}
                    }
                },
                {
                    className = "class vdk_physics::RigidBody",
                    isEnable = true,
                    id = 3, --Identificador unico componente
    
                    initializationVariables = {
                        
                        float = {name = "mass", value = 20.0, type0 = "float"},
                        int = {name = "myBodyType", value = 0, type0 = "int"}, --0 es Dinamico, cualquier otro valor es Estatico
                        canUseDamping = {name = "useDamping", value = true, type0 = "bool"},
                        damping = {name = "damping", value = 0.05, type0 = "float"} --Valores no muy altos son aconsejados o la velocidad se corta abruptamente al usar addForce

                    }
                }
    
            }
    
        },{

            name = "GameObjectY",
            isActive = true,
            id = 2, --Identificador unico entidad
    
            Components = {
                {
                    className = "class vdk_EC::Transform",
                    isEnable = true,
                    id = 4,
                    initializationVariables = {
                        { name = "position", value = {0.0, 0.0, 0.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
    
                    className = "class vdk_EC::MyComponent",
                    isEnable = true,
                    id = 5, --Identificador unico componente
    
                    initializationVariables = {
    
                        float = {name = "velocity", value = 22.432, type0 = "float" },
                        string = {name = "name", value = "nombreCosa", type0 = "string"},
                        bool = {name = "isReady", value = false, type0 = "bool"},
                        int = {name = "jumpForce", value = 3, type0 = "int"},
                        vector = {name = "position", value = {12, 45, 67}, type0 = "vector", type1 = "int"},
                        vector2 = {name = "test", value = {{4, 6, 7}, {5, 7}, {67}}, type0 = "vector", type1 = "vector", type2 = "int"},
                        map = {name = "mapTest", value = {{name = "As", value = 7}, {name = "Bs", value = 8}}, type0 = "map", type1 = "int"},
                        struct = {name = "characteristics", value = { {name = "high", value = 5, type0 = "int"},{name = "armPosition", value = {4, 6, 7}, type0 = "vector", type1 = "int"}}, type0 = "struct"}
    
                    }
    
                },
                {
                    className = "class vdk_physics::Collider",
                    isEnable = true,
                    id = 6, --Identificador unico componente
    
                    initializationVariables = {
                        trigger = {name = "isTrigger", value = false, type0 = "bool"},

                        shape = {
                            name = "shapeData", 
                            value = { 
                                {name = "type", value = 0, type0 = "int"},
                                {name = "hx", value = 5, type0 = "float"},
                                {name = "hy", value = 0.4, type0 = "float"},
                                {name = "hz", value = 5, type0 = "float"}
                            }, 
                            type0 = "struct"
                        },                        
                        
                        material ={
                            name = "materialData", 
                            value = { 
                                {name = "staticFriction", value = 1, type0 = "float"},
                                {name = "dynamicFriction", value = 1, type0 = "float"},
                                {name = "restitution", value = 0, type0 = "float"}
                            }, 
                            type0 = "struct"
                        },
                        int = {name = "collisionLayer", value = 0, type0 = "int"}
                    }
                },
                {
                    className = "class vdk_physics::RigidBody",
                    isEnable = true,
                    id = 7, --Identificador unico componente
    
                    initializationVariables = {
                        
                        float = {name = "mass", value = 20.0, type0 = "float"},
                        int = {name = "myBodyType", value = 1, type0 = "int"}, --0 es Dinamico, cualquier otro valor es Estatico
                        canUseDamping = {name = "useDamping", value = true, type0 = "bool"},
                        damping = {name = "damping", value = 0.05, type0 = "float"} --Valores no muy altos son aconsejados o la velocidad se corta abruptamente al usar addForce
    
                    }
                }
    
            }
    
        }

    }
    
}
