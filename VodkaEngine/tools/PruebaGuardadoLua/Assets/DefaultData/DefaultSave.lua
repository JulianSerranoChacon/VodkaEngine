Scene = {
    GameObjects = {
        {
           name = "GameObject1",
           isActive = true,
           id = 52,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 53,
                   initializationVariables = {

                    { name = "position", value = {8.46,2.82,6.05}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                }

            }
        },

        {
           name = "GameObject2",
           isActive = true,
           id = 54,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 55,
                   initializationVariables = {

                    { name = "position", value = {-0.2091579,2.660538,3.74}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0.9999025,0.009163939,1.664752E-09,-0.01053735}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class ChangeSceneTest",
                   isEnable = true,
                   id = 56,
                   initializationVariables = {

                    { name = "transformReference", value =  53, type0 = "int"},
                    { name = "GameObjectReference", value =  52, type0 = "int"},
                    { name = "prefabReference", value =  47, type0 = "int"}
                   }
                }

            }
        }

    }
}
