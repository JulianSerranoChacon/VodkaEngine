Scene = {
    GameObjects = {
        {
           name = "GameObject",
           isActive = true,
           id = 9,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 10,
                   initializationVariables = {

                    { name = "position", value = {-0.02374779,7.563063,0.6904858}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { 11}, type0 = "vector", type1 = "int"}
                   }
                }

            }
        },

        {
           name = "GameObject (1)",
           isActive = true,
           id = 11,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 12,
                   initializationVariables = {

                    { name = "position", value = {0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { 15}, type0 = "vector", type1 = "int"}
                   }
                },

                {
                   className = "class vdk_basic_components::SoundEmitter",
                   isEnable = true,
                   id = 13,
                   initializationVariables = {

                    { name = "audioClip", value = "Assets/sonidos/hombreOceano.mp3",type0 = "string"},
                    { name = "audioID", value = 0,type0 = "int"},
                    { name = "minDistance", value = 10,type0 = "float"},
                    { name = "maxDistance", value = 100,type0 = "float"},
                    { name = "soundGroup", value = 0,type0 = "int"},
                    { name = "playOnAwake", value = true,type0 = "bool"},
                    { name = "loop", value = false,type0 = "bool"},
                    { name = "paused", value = false,type0 = "bool"}
                   }
                },

                {
                   className = "class vdk_basic_components::LightComponent",
                   isEnable = true,
                   id = 14,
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
        },

        {
           name = "GameObject (2)",
           isActive = true,
           id = 15,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 16,
                   initializationVariables = {

                    { name = "position", value = {0, 0,0}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { -1 },type0 = "vector", type1 = "int"}
                   }
                },

                {
                   className = "class vdk_basic_components::AudioListener",
                   isEnable = true,
                   id = 17,
                   initializationVariables = {

                    { name = "soundGroup", value = 0,type0 = "int"}
                   }
                },

                {
                   className = "class vdk_basic_components::AudioListener",
                   isEnable = true,
                   id = 18,
                   initializationVariables = {

                    { name = "soundGroup", value = 0,type0 = "int"}
                   }
                },

                {
                   className = "class vdk_physics::Collider",
                   isEnable = true,
                   id = 19,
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
        }

    }
}
