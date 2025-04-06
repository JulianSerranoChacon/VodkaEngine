Scene = {
    GameObjects = {
        {
           name = "GameObject1",
           isActive = true,
           id = 0,
           Components = {
                {
                   className = "class vdk_basic_components::GameObject1",
                   isEnable = true,
                   id = 1,
                   initializationVariables = {

                    { name = "testVector", values = {{10,15}, {45,50}, {6,11} }, type0 = "vector", type1 = "vector", type2 = "float"},
                    { name = "testMap", values = {{ name = "uno", value = 1}, { name = "dos", value = 2}, { name = "tres", value = 3} }, type0 = "map", type1 = "float"},
                    { name = "myStructInstance", values = { { name = "myInt", values = 45,type0 = "int"},{ name = "myFloat", values = 4,5,type0 = "float"},{ name = "myString", values = "a",type0 = "string"} }, type0 = "struct"}
                   }
                }

            }
        }

    }
}
