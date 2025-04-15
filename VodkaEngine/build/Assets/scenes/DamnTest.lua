Scene = {
    GameObjects = {
        {
           name = "Floor",
           isActive = true,
           id = 68,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 69,
                   initializationVariables = {

                    { name = "position", value = {0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {10,0.05,10}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 70,
                   initializationVariables = {

                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "",type0 = "string"}
                   }
                },

                {
                   className = "class vdk_physics::Collider",
                   isEnable = true,
                   id = 71,
                   initializationVariables = {

                    { name = "isTrigger", value = false,type0 = "bool"},
                    { name = "colliderType", value =  0, type0 = "int"},
                    { name = "material", value = { { name = "staticFriction", value = 0.2,type0 = "float"},{ name = "dynamicFriction", value = 0.1,type0 = "float"},{ name = "restitution", value = 0,type0 = "float"} }, type0 = "struct"},
                    { name = "boxCollider", value = { { name = "sizeX", value = 10,type0 = "float"},{ name = "sizeY", value = 0.1,type0 = "float"},{ name = "sizeZ", value = 10,type0 = "float"} }, type0 = "struct"},
                    { name = "sphereColliderRadius", value = 1,type0 = "float"},
                    { name = "capsuleCollider", value = { { name = "radius", value = 1,type0 = "float"},{ name = "halfHeight", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "collisionLayer", value = 0,type0 = "int"}
                   }
                }

            }
        },

        {
           name = "Player",
           isActive = true,
           id = 72,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 73,
                   initializationVariables = {

                    { name = "position", value = {0,4.02,5.16}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::CameraComponent",
                   isEnable = true,
                   id = 74,
                   initializationVariables = {

                    { name = "cameraName", value = "MainCamera",type0 = "string"},
                    { name = "fieldOfView", value = 60,type0 = "float"},
                    { name = "aspectRatio", value = 1.777778,type0 = "float"},
                    { name = "nearClipDistance", value = 0.1,type0 = "float"},
                    { name = "farClipDistance", value = 1000,type0 = "float"}
                   }
                },

                {
                   className = "class vdk_physics::RigidBody",
                   isEnable = true,
                   id = 75,
                   initializationVariables = {

                    { name = "rigidbodyType", value =  0, type0 = "int"},
                    { name = "mass", value = 50,type0 = "float"},
                    { name = "useDamping", value = true,type0 = "bool"},
                    { name = "damping", value = 0.5,type0 = "float"}
                   }
                },

                {
                   className = "class vdk_physics::Collider",
                   isEnable = true,
                   id = 76,
                   initializationVariables = {

                    { name = "isTrigger", value = false,type0 = "bool"},
                    { name = "colliderType", value =  2, type0 = "int"},
                    { name = "material", value = { { name = "staticFriction", value = 0.5,type0 = "float"},{ name = "dynamicFriction", value = 0.5,type0 = "float"},{ name = "restitution", value = 0,type0 = "float"} }, type0 = "struct"},
                    { name = "boxCollider", value = { { name = "sizeX", value = 1,type0 = "float"},{ name = "sizeY", value = 1,type0 = "float"},{ name = "sizeZ", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "sphereColliderRadius", value = 1,type0 = "float"},
                    { name = "capsuleCollider", value = { { name = "radius", value = 0.5,type0 = "float"},{ name = "halfHeight", value = 0.5,type0 = "float"} }, type0 = "struct"},
                    { name = "collisionLayer", value = 0,type0 = "int"}
                   }
                },

                {
                   className = "class PlayerMovement",
                   isEnable = true,
                   id = 77,
                   initializationVariables = {

                    { name = "movementSpeed", value = 15,type0 = "float"},
                    { name = "jumpStrength", value = 15,type0 = "float"}
                   }
                },

                {
                   className = "class PlayerCamera",
                   isEnable = true,
                   id = 78,
                   initializationVariables = {

                    { name = "sensitivityX", value = 1,type0 = "float"}
                   }
                }

            }
        },

        {
           name = "light",
           isActive = true,
           id = 79,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 80,
                   initializationVariables = {

                    { name = "position", value = {-31.8,36.4,-14.6}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::LightComponent",
                   isEnable = true,
                   id = 81,
                   initializationVariables = {

                    { name = "lightType", value =  1, type0 = "int"},
                    { name = "attenuation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "direction", value = {-16.12426,1,5.196322}, type0 = "vector", type1 = "float"},
                    { name = "diffuseColor", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "specularColor", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "spotLightParameters", value = {30,45,0}, type0 = "vector", type1 = "float"},
                    { name = "isOn", value = true,type0 = "bool"},
                    { name = "castShadows", value = true,type0 = "bool"},
                    { name = "intensity", value = 1,type0 = "float"}
                   }
                }

            }
        },

        {
           name = "Cube",
           isActive = true,
           id = 82,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 83,
                   initializationVariables = {

                    { name = "position", value = {-0.68,8.7,-0.02}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_physics::RigidBody",
                   isEnable = true,
                   id = 84,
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
                   id = 85,
                   initializationVariables = {

                    { name = "isTrigger", value = false,type0 = "bool"},
                    { name = "colliderType", value =  0, type0 = "int"},
                    { name = "material", value = { { name = "staticFriction", value = 0.5,type0 = "float"},{ name = "dynamicFriction", value = 0.5,type0 = "float"},{ name = "restitution", value = 0.75,type0 = "float"} }, type0 = "struct"},
                    { name = "boxCollider", value = { { name = "sizeX", value = 1,type0 = "float"},{ name = "sizeY", value = 1,type0 = "float"},{ name = "sizeZ", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "sphereColliderRadius", value = 1,type0 = "float"},
                    { name = "capsuleCollider", value = { { name = "radius", value = 1,type0 = "float"},{ name = "halfHeight", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "collisionLayer", value = 0,type0 = "int"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 86,
                   initializationVariables = {

                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "Rojo.material",type0 = "string"}
                   }
                }

            }
        }

    }
}
