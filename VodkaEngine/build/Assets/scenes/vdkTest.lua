Scene = {
    GameObjects = {
        {
           name = "box",
           isActive = true,
           id = 0,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 1,
                   initializationVariables = {

                    { name = "position", value = {0,3.52,0}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0,0,0,1}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 2,
                   initializationVariables = {

                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "Rojo.material",type0 = "string"}
                   }
                }

            }
        },

        {
           name = "floor",
           isActive = true,
           id = 3,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 4,
                   initializationVariables = {

                    { name = "position", value = {0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0,0,0,1}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 5,
                   initializationVariables = {

                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "",type0 = "string"}
                   }
                }

            }
        },

        {
           name = "camera",
           isActive = true,
           id = 6,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 7,
                   initializationVariables = {

                    { name = "position", value = {0,2.82,-5.35}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0,0,0,1}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::CameraComponent",
                   isEnable = true,
                   id = 8,
                   initializationVariables = {

                    { name = "fieldOfView", value = 60,type0 = "float"},
                    { name = "aspectRatio", value = 1.777778,type0 = "float"},
                    { name = "nearClipDistance", value = 0.1,type0 = "float"},
                    { name = "farClipDistance", value = 1000,type0 = "float"}
                   }
                }

            }
        }

    },
    Prefabs = {

    }
}
