Scene = {
    GameObjects = {
        {
           name = "GameObject1",
           isActive = true,
           id = 20,
           Components = {
                {
                   className = "class TestComponent",
                   isEnable = true,
                   id = 21,
                   initializationVariables = {

                    { name = "myGOReference", value =  22, type0 = "int"},
                    { name = "myComponentReference", value =  23, type0 = "int"}
                   }
                }

            }
        },

        {
           name = "GameObject2",
           isActive = true,
           id = 22,
           Components = {
                {
                   className = "class vdk_basic_components::LightComponent",
                   isEnable = true,
                   id = 23,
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
                },

                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 24,
                   initializationVariables = {

                    { name = "position", value = {-0.2091579,2.660538,3.74}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0.9999025,0.009163939,1.664752E-09,-0.01053735}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                }

            }
        }

    }
}
