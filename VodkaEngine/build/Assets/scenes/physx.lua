Scene = {
    GameObjects = {
        {
           name = "box",
           isActive = true,
           id = 107,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 108,
                   initializationVariables = {

                    { name = "position", value = {0,3.52,0}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 109,
                   initializationVariables = {

                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "Rojo.material",type0 = "string"}
                   }
                },

                {
                   className = "class vdk_physics::Collider",
                   isEnable = true,
                   id = 110,
                   initializationVariables = {

                    { name = "isTrigger", value = false,type0 = "bool"},
                    { name = "colliderType", value =  0, type0 = "int"},
                    { name = "material", value = { { name = "staticFriction", value = 0.5,type0 = "float"},{ name = "dynamicFriction", value = 0.5,type0 = "float"},{ name = "restitution", value = 0.5,type0 = "float"} }, type0 = "struct"},
                    { name = "boxCollider", value = { { name = "sizeX", value = 1,type0 = "float"},{ name = "sizeY", value = 1,type0 = "float"},{ name = "sizeZ", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "sphereColliderRadius", value = 1,type0 = "float"},
                    { name = "capsuleCollider", value = { { name = "radius", value = 1,type0 = "float"},{ name = "halfHeight", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "collisionLayer", value = 1,type0 = "int"}
                   }
                },

                {
                   className = "class vdk_physics::RigidBody",
                   isEnable = true,
                   id = 111,
                   initializationVariables = {

                    { name = "rigidbodyType", value =  0, type0 = "int"},
                    { name = "mass", value = 1,type0 = "float"},
                    { name = "useDamping", value = true,type0 = "bool"},
                    { name = "damping", value = 0.5,type0 = "float"}
                   }
                }

            }
        },

        {
           name = "floor",
           isActive = true,
           id = 112,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 113,
                   initializationVariables = {

                    { name = "position", value = {0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0.9999954,0,0.003054288,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {10,0.005,10}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 114,
                   initializationVariables = {

                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "",type0 = "string"}
                   }
                },

                {
                   className = "class vdk_physics::Collider",
                   isEnable = true,
                   id = 115,
                   initializationVariables = {

                    { name = "isTrigger", value = false,type0 = "bool"},
                    { name = "colliderType", value =  0, type0 = "int"},
                    { name = "material", value = { { name = "staticFriction", value = 0.5,type0 = "float"},{ name = "dynamicFriction", value = 0.5,type0 = "float"},{ name = "restitution", value = 0.5,type0 = "float"} }, type0 = "struct"},
                    { name = "boxCollider", value = { { name = "sizeX", value = 20,type0 = "float"},{ name = "sizeY", value = 0.01,type0 = "float"},{ name = "sizeZ", value = 20,type0 = "float"} }, type0 = "struct"},
                    { name = "sphereColliderRadius", value = 1,type0 = "float"},
                    { name = "capsuleCollider", value = { { name = "radius", value = 1,type0 = "float"},{ name = "halfHeight", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "collisionLayer", value = 1,type0 = "int"}
                   }
                }

            }
        },

        {
           name = "camera",
           isActive = true,
           id = 116,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 117,
                   initializationVariables = {

                    { name = "position", value = {0,2.82,-5.35}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0.9691587,-0.1766149,-0.05390082,0.1631971}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::CameraComponent",
                   isEnable = true,
                   id = 118,
                   initializationVariables = {

                    { name = "cameraName", value = "MainCamera",type0 = "string"},
                    { name = "fieldOfView", value = 60,type0 = "float"},
                    { name = "aspectRatio", value = 1.777778,type0 = "float"},
                    { name = "nearClipDistance", value = 0.1,type0 = "float"},
                    { name = "farClipDistance", value = 1000,type0 = "float"}
                   }
                }

            }
        },

        {
           name = "light",
           isActive = true,
           id = 119,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 120,
                   initializationVariables = {

                    { name = "position", value = {5.95,9.54,14.44}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::LightComponent",
                   isEnable = true,
                   id = 121,
                   initializationVariables = {

                    { name = "lightType", value =  1, type0 = "int"},
                    { name = "attenuation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "direction", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "diffuseColor", value = {1,0,0}, type0 = "vector", type1 = "float"},
                    { name = "specularColor", value = {0,0,1}, type0 = "vector", type1 = "float"},
                    { name = "spotLightParameters", value = {30,45,0}, type0 = "vector", type1 = "float"},
                    { name = "isOn", value = true,type0 = "bool"},
                    { name = "castShadows", value = true,type0 = "bool"},
                    { name = "intensity", value = 1,type0 = "float"}
                   }
                }

            }
        },

        {
           name = "audioListener",
           isActive = true,
           id = 122,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 123,
                   initializationVariables = {

                    { name = "position", value = {2.43,1.492804,-3.02}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::AudioListener",
                   isEnable = true,
                   id = 124,
                   initializationVariables = {

                    { name = "soundGroup", value = 1,type0 = "int"}
                   }
                }

            }
        },

        {
           name = "soundEmitter",
           isActive = true,
           id = 125,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 126,
                   initializationVariables = {

                    { name = "position", value = {2.43,1.492804,-3.02}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                }

            }
        },

        {
           name = "userTest",
           isActive = true,
           id = 127,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 128,
                   initializationVariables = {

                    { name = "position", value = {0.03,1.492804,2.25}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class UserComponentTest",
                   isEnable = true,
                   id = 129,
                   initializationVariables = {

                    { name = "mapExample", value = {{ name = "uno", value = 1}, { name = "dos", value = 2} }, type0 = "map", type1 = "int"}
                   }
                }

            }
        }

    }
}
