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

                    { name = "rigidbodyType", value =  0, type0 = "int"},
                    { name = "mass", value = 1,type0 = "float"},
                    { name = "useDamping", value = true,type0 = "bool"},
                    { name = "damping", value = 0.5,type0 = "float"}
                   }
                },

                {
                   className = "class vdk_physics::Collider",
                   isEnable = true,
                   id = 2,
                   initializationVariables = {

                    { name = "isTrigger", value = false,type0 = "bool"},
                    { name = "colliderType", value =  0, type0 = "int"},
                    { name = "material", value = { { name = "staticFriction", value = 0.5,type0 = "float"},{ name = "dynamicFriction", value = 0.5,type0 = "float"},{ name = "restitution", value = 0.5,type0 = "float"} }, type0 = "struct"},
                    { name = "boxCollider", value = { { name = "sizeX", value = 1,type0 = "float"},{ name = "sizeY", value = 1,type0 = "float"},{ name = "sizeZ", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "sphereColliderRadius", value = 1,type0 = "float"},
                    { name = "capsuleCollider", value = { { name = "radius", value = 1,type0 = "float"},{ name = "halfHeight", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "collisionLayer", value = 0,type0 = "int"}
                   }
                }

            }
        },

        {
           name = "PruebaPrefab",
           isActive = true,
           id = 3,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 4,
                   initializationVariables = {

                    { name = "position", value = {44.98,2.82,-6.05}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { -1 },type0 = "vector", type1 = "int"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 5,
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
           id = 6,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 7,
                   initializationVariables = {

                    { name = "position", value = {8.22,2.82,6.05}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { -1 },type0 = "vector", type1 = "int"}
                   }
                },

                {
                   className = "class vdk_basic_components::LightComponent",
                   isEnable = true,
                   id = 8,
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
