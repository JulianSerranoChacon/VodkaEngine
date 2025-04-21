Scene = {
    GameObjects = {
        {
           name = "Prefab01",
           isActive = true,
           id = 0,
           Components = {
                {
                   className = "class vdk_physics::RigidBody",
                   isEnable = true,
                   id = 1,
                   initializationVariables = {

                    { name = "rigidbodyType", value =  1, type0 = "int"},
                    { name = "mass", value = 1,type0 = "float"},
                    { name = "useDamping", value = true,type0 = "bool"},
                    { name = "damping", value = 0.5,type0 = "float"}
                   }
                }

            }
        },

        {
           name = "PruebaPrefab",
           isActive = true,
           id = 2,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 3,
                   initializationVariables = {

                    { name = "position", value = {44.98,2.82,6.05}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { },type0 = "vector"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 4,
                   initializationVariables = {

                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "Rojo.material",type0 = "string"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 4,
                   initializationVariables = {

                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "Rojo.material",type0 = "string"}
                   }
                }

            }
        },

        {
           name = "Prefab02",
           isActive = true,
           id = 5,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 6,
                   initializationVariables = {

                    { name = "position", value = {8.22,2.82,6.05}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { },type0 = "vector"}
                   }
                },

                {
                   className = "class vdk_basic_components::LightComponent",
                   isEnable = true,
                   id = 7,
                   initializationVariables = {

                    { name = "lightType", value =  0, type0 = "int"},
                    { name = "attenuation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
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
