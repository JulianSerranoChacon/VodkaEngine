Scene = {

    GameObjects = {

        G0 = {

            name = "GameObjectX",
            isActive = true,
            id = 0, --Identificador unico entidad
    
            Components = {
    
                C0 = {
    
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
                C1 = {
    
                    className = "class TestComponent",
                    isEnable = true,
                    id = 2, --Identificador unico componente
    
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
    
                }
    
            }
    
        }

        

    }
    

}
