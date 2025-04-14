Scene = {
    GameObjects = {
        {
           name = "GameObject1",
           isActive = true,
           id = 19,
           Components = {
                {
                   className = "class vdk_basic_components::TestComponent",
                   isEnable = true,
                   id = 20,
                   initializationVariables = {

                    { name = "myGOReference", value =  21, type0 = "int"},
                    { name = "myComponentReference", value =  22, type0 = "int"}
                   }
                }

            }
        },

        {
           name = "GameObject2",
           isActive = true,
           id = 21,
           Components = {
                {
                   className = "class vdk_basic_components::LightComponent",
                   isEnable = true,
                   id = 22,
                   initializationVariables = {

                    { name = "lightType", value =  0, type0 = "int"},
                    { name = "attenuation", value = {10,1,0.09,0.032}, type0 = "vector", type1 = "float"},
                    { name = "direction", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "diffuseColor", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "specularColor", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "spotLightParameters", value = {30,45,0}, type0 = "vector", type1 = "float"},
                    { name = "isOn", value = true,type0 = "bool"},
                    { name = "castShadows", value = true,type0 = "bool"},
                    { name = "intensity", value = 1,type0 = "float"}
                   }
                }

            }
        }

    }
}
