Scene = {

    GameObjects = {
        {
            name = "camera",
            isActive = true,
            id = 0,

            Components = {
                {
                    className = "class vdk_EC::Transform",
                    isEnable = true,
                    id = 0,
                    initializationVariables = {
                        { name = "position", value = {10.0, 0.0, 10.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
                    className = "class vdk_basic_components::CameraComponent",
                    isEnable = true,
                    id = 1,
                    initializationVariables = {
                        { name = "nearClipDistance", value = 5, type0="int"},
                        { name = "farClipDistance", value = 999999, type0="int"},
                        { name = "fov", value = 90, type0="int"}
                    }
                }
            }
        },
        {
            name = "sinbad",
            isActive = true,
            id = 1, --Identificador unico entidad
    
            Components = {
                {
                    className = "class vdk_EC::Transform",
                    isEnable = true,
                    id = 3,
                    initializationVariables = {
                        { name = "position", value = {0.0, 0.0, 0.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
                    className = "class vdk_basic_components::RenderObject",
                    isEnable = true,
                    id = 4, --Identificador unico componente
                    initializationVariables = {
                        {name = "mesh", value = "Sinbad.mesh", type0="string"}
                    }
                }
            }
        },
        {
            name = "light",
            isActive = true,
            id = 2,
    
            Components = {
                {   
                    className = "class vdk_EC::Transform",
                    isEnable = true,
                    id = 5,
                    initializationVariables = {
                        { name = "position", value = {0.0, 0.0, 5.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
                    className = "class vdk_basic_components::LightComponent",
                    isEnable = true,
                    id = 6,
                    initializationVariables = { --en teoria si lo dejamos vacío se inicializa con defaults excepto la dirección.
                        {name = "lightType", value = "SPOT", type0="string"}, --POINT, DIRECTIONAL. SPOT, RECT
                        {name = "castShadows", value = true, type0="bool"},
                        {name = "direction", value = {0.0, 0.0, -1.0}, type0="vector", type1="float"},
                        {name = "spotLightParams", value = {0.0, 0.0, 0.0}, type0="vector", type1="float"}, --{innerAngle, outerAngle, falloff}
                        {name = "diffuseColor", value = {1.0, 0.5, 0.0}, type0="vector", type1="float"},
                        {name = "specularColor", value = {1.0, 0.5, 0.0}, type0="vector", type1="float"},
                        {name = "attenuation" , value = {1.0, 0.0, 0.0, 0.0}, type0="vector", type1="float"}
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
                    id = 7,
                    initializationVariables = {
                        { name = "position", value = {0.0, 0.0, 5.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
                    className = "class vdk_basic_components::LightComponent",
                    isEnable = true,
                    id = 8,
                    initializationVariables = { --en teoria si lo dejamos vacío se inicializa con defaults excepto la dirección.
                        {name = "lightType", value = "DIRECTIONAL", type0="string"}, --POINT, DIRECTIONAL, SPOT, RECT
                        {name = "castShadows", value = true, type0="bool"},
                        {name = "direction", value = {0.0, 0.0, -1.0}, type0="vector", type1="float"},
                        {name = "spotLightParams", value = {0.0, 0.0, 0.0}, type0="vector", type1="float"}, --{innerAngle, outerAngle, falloff}
                        {name = "diffuseColor", value = {1.0, 0.5, 0.0}, type0="vector", type1="float"},
                        {name = "specularColor", value = {1.0, 0.5, 0.0}, type0="vector", type1="float"},
                        {name = "attenuation" , value = {1.0, 0.0, 0.0, 0.0}, type0="vector", type1="float"}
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
