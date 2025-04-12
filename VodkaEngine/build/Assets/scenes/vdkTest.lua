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
                },

                {
                   className = "class vdk_physics::Collider",
                   isEnable = true,
                   id = 3,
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
                   id = 4,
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
           id = 5,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 6,
                   initializationVariables = {

                    { name = "position", value = {0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0,0.003054288,0,0.9999954}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {10,0.005,10}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 7,
                   initializationVariables = {

                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "",type0 = "string"}
                   }
                },

                {
                   className = "class vdk_physics::Collider",
                   isEnable = true,
                   id = 8,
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
           id = 9,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 10,
                   initializationVariables = {

                    { name = "position", value = {0,2.82,-5.35}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0,0,0,1}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::CameraComponent",
                   isEnable = true,
                   id = 11,
                   initializationVariables = {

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
           id = 12,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 13,
                   initializationVariables = {

                    { name = "position", value = {5.95,9.54,14.44}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0,0,0,1}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::LightComponent",
                   isEnable = true,
                   id = 14,
                   initializationVariables = {

                    { name = "lightType", value =  1, type0 = "int"},
                    { name = "attenuation", value = { { name = "range", value = 36.86,type0 = "float"},{ name = "constant", value = 1,type0 = "float"},{ name = "linear", value = 0.09,type0 = "float"},{ name = "quadratic", value = 1.26,type0 = "float"} }, type0 = "struct"},
                    { name = "direction", value = {-1.362582,1,-1.213406}, type0 = "vector", type1 = "float"},
                    { name = "diffuseColor", value = { { name = "red", value = 1,type0 = "float"},{ name = "green", value = 1,type0 = "float"},{ name = "blue", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "specularColor", value = { { name = "red", value = 1,type0 = "float"},{ name = "green", value = 1,type0 = "float"},{ name = "blue", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "spotlightParameters", value = { { name = "innerAngle", value = 30,type0 = "float"},{ name = "outerAngle", value = 60,type0 = "float"},{ name = "angleAttenuation", value = 1,type0 = "float"} }, type0 = "struct"},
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
           id = 15,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 16,
                   initializationVariables = {

                    { name = "position", value = {2.43,1.492804,-3.02}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0,0,0,1}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::AudioListener",
                   isEnable = true,
                   id = 17,
                   initializationVariables = {

                    { name = "soundGroup", value = 1,type0 = "int"}
                   }
                }

            }
        },

        {
           name = "soundEmitter",
           isActive = true,
           id = 18,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 19,
                   initializationVariables = {

                    { name = "position", value = {2.43,1.492804,-3.02}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0,0,0,1}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::SoundEmitter",
                   isEnable = true,
                   id = 20,
                   initializationVariables = {

                    { name = "audioClip", value = "C:/Users/adria/OneDrive/Documentos/GitHub/2425-Grupo03-VodkaEngine/VodkaEngine/build/assets/sonidos/Basilisco.mp3",type0 = "string"},
                    { name = "audioID", value = 0,type0 = "int"},
                    { name = "minDistance", value = 1,type0 = "float"},
                    { name = "maxDistance", value = 100,type0 = "float"},
                    { name = "soundGroup", value = 0,type0 = "int"},
                    { name = "playOnAwake", value = true,type0 = "bool"},
                    { name = "loop", value = false,type0 = "bool"},
                    { name = "paused", value = false,type0 = "bool"}
                   }
                }

            }
        },

        {
           name = "userTest",
           isActive = true,
           id = 21,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 22,
                   initializationVariables = {

                    { name = "position", value = {0.03,1.492804,2.25}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0,0,0,1}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                   }
                },

                {
                   className = "class vdk_basic_components::UserComponentTest",
                   isEnable = true,
                   id = 23,
                   initializationVariables = {

                    { name = "mapExample", value = {{ name = "uno", value = 1}, { name = "dos", value = 2} }, type0 = "map", type1 = "int"}
                   }
                }

            }
        }

    },
    Prefabs = {
    }
}
