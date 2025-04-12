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

                    { name = "myGOReference", values =  2, type0 = "int"},
                    { name = "myComponentReference", values =  3, type0 = "int"}
                   }
                }

            }
        },

        {
           name = "GameObject2",
           isActive = true,
           id = 2,
           Components = {
                {
                   className = "class vdk_basic_components::Light",
                   isEnable = true,
                   id = 3,
                   initializationVariables = {

                    { name = "lightType", values =  0, type0 = "int"},
                    { name = "attenuation", values = { { name = "range", values = 10,type0 = "float"},{ name = "constant", values = 1,type0 = "float"},{ name = "linear", values = 0,09,type0 = "float"},{ name = "quadratic", values = 0,032,type0 = "float"} }, type0 = "struct"},
                    { name = "direction", values = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "diffuseColor", values = { { name = "red", values = 1,type0 = "float"},{ name = "green", values = 1,type0 = "float"},{ name = "blue", values = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "specularColor", values = { { name = "red", values = 1,type0 = "float"},{ name = "green", values = 1,type0 = "float"},{ name = "blue", values = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "spotlightParameters", values = { { name = "innerAngle", values = 30,type0 = "float"},{ name = "outerAngle", values = 60,type0 = "float"},{ name = "angleAttenuation", values = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "isOn", values = true,type0 = "bool"},
                    { name = "castShadows", values = true,type0 = "bool"},
                    { name = "intensity", values = 1,type0 = "float"}
                   }
                }

            }
        }

    }
}
