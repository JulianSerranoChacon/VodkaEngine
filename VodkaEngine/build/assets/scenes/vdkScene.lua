Scene = {
    GameObjects = {
        {
           name = "GameObject1",
           isActive = true,
           id = 0,
           Components = {
                {
                   className = "class vdk_basic_components::TestComponent",
                   isEnable = true,
                   id = 1,
                   initializationVariables = {

                    { name = "position", values = 0,type0 = "float"},
                    { name = "scale", values = 34,67,type0 = "double"},
                    { name = "hola", values = "Hola",type0 = "string"},
                    { name = "isReady", values = false,type0 = "bool"},
                    { name = "testStack", values = {56,6}, type0 = "vector", type1 = "float"},
                    { name = "testVector", values = {{10,15}, {45,50}, {6,11} }, type0 = "vector", type1 = "vector", type2 = "float"},
                    { name = "testMap", values = {{ name = "hola", value = 55} } type0 = "map", type1 = "float"},
                    { name = "testMap2", values = {{ name = "uno", value = 1}, { name = "dos", value = 2} }, type0 = "map", type1 = "float"},
                    { name = "myStructInstance", values = { { name = "myInt", values = 45,type0 = "int"},{ name = "myFloat", values = 4,5,type0 = "float"},{ name = "myString", values = "a",type0 = "string"} }, type0 = "struct"}
                   }
                }

                {
                   className = "class vdk_basic_components::Transform",
                   isEnable = true,
                   id = 2,
                   initializationVariables = {

                    { name = "position", values = {0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "rotation", values = {0,0,0,1}, type0 = "vector", type1 = "float"},
                    { name = "scale", values = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                }

            }
        }

    }
}
