Scene = {

    GameObjects = {
        {
            name = "Player",
            isActive = true,
            id = 0,

            Components = {
                {
                    className = "class vdk_EC::Transform",
                    isEnable = true,
                    id = 100,
                    initializationVariables = {
                        { name = "position", value = {0.0, 0.0, 10.0}, type0 = "vector", type1= "float" },
                        { name = "scale", value = {1.0, 1.0, 1.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
                    className = "class vdk_basic_components::CameraComponent",
                    isEnable = true,
                    id = 1,
                    initializationVariables = {
                        { name = "nearClipDistance", value = 5, type0="int"},
                        { name = "farClipDistance", value = 999999, type0="int"},
                        { name = "fov", value = 70, type0="int"}
                    }
                },
                {
                    className = "class PlayerMovement",
                    isEnable = true,
                    id = 2,
                    initializationVariables = {
                        { name = "movementSpeed", value = 1, type0="float"},
                        { name = "jumpStrength", value = 1, type0="float"}
                    }
                },
                {
                    className = "class PlayerCamera",
                    isEnable = true,
                    id = 3,
                    initializationVariables = {
                        { name = "sensitivityX", value = 0.3, type0="float"}
                    }
                },
                {
                    className = "class ChangeSceneTest",
                    isEnable = true,
                    id = 4,
                    initializationVariables = { }
                }
            }
        },
        {
            name = "Floor",
            isActive = true,
            id = 1,
            Components = {
                {
                    className = "class vdk_EC::Transform",
                    isEnable = true,
                    id = 10,
                    initializationVariables = {
                        { name = "position", value = {0.0, 0.0, 0.0}, type0 = "vector", type1= "float" },
                        { name = "scale", value = {10.0, 10.0, 10.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
                    className = "class vdk_basic_components::RenderObject",
                    isEnable = true,
                    id = 11, --Identificador unico componente
                    initializationVariables = {
                        {name = "mesh", value = "cube.mesh", type0="string"},
                        {name = "material", value = "Rojo", type0="string"}
                    }
                }
            }
        },
        {
            name = "sinbad",
            isActive = true,
            id = 2, --Identificador unico entidad
    
            Components = {
                {
                    className = "class vdk_EC::Transform",
                    isEnable = true,
                    id = 20,
                    initializationVariables = {
                        { name = "position", value = {0.0, 0.0, 0.0}, type0 = "vector", type1= "float" },
                        { name = "scale", value = {1.0, 1.0, 1.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
                    className = "class vdk_basic_components::RenderObject",
                    isEnable = true,
                    id = 21, --Identificador unico componente
                    initializationVariables = {
                        {name = "mesh", value = "Barrel.mesh", type0="string"},
                        {name = "material", value = "Rojo", type0="string"}
                    }
                }
            }
        },
        {
            name = "lightDirectional",
            isActive = true,
            id = 3,
    
            Components = {
                {   
                    className = "class vdk_EC::Transform",
                    isEnable = true,
                    id = 30,
                    initializationVariables = {
                        { name = "position", value = {0.0, 0.0, 5.0}, type0 = "vector", type1= "float" },
                        { name = "scale", value = {1.0, 1.0, 1.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
                    className = "class vdk_basic_components::LightComponent",
                    isEnable = true,
                    id = 31,
                    initializationVariables = { --en teoria si lo dejamos vacío se inicializa con defaults excepto la dirección.
                        {name = "lightType", value = "DIRECTIONAL", type0="string"}, --POINT, DIRECTIONAL, SPOT, RECT
                        {name = "castShadows", value = true, type0="bool"},
                        {name = "direction", value = {0.0, -1.0, -0.5}, type0="vector", type1="float"},
                        {name = "spotLightParams", value = {0.0, 0.0, 0.0}, type0="vector", type1="float"}, --{innerAngle, outerAngle, falloff}
                        {name = "diffuseColor", value = {0.8, 0.8, 0.8}, type0="vector", type1="float"},
                        {name = "specularColor", value = {0.2, 0.2, 0.2}, type0="vector", type1="float"},
                        {name = "attenuation" , value = {0.0, 0.0, 0.0, 0.0}, type0="vector", type1="float"}
                    }
                }
            }
        }
    },

    

    Prefabs = {

        MyPrefab = {

            name = "MyPrefab",
            id = 3 --Habria que hardcodear el id, no creo
            
        }

    }
    

}
