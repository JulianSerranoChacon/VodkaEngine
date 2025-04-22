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
                    id = 0,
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
                        { name = "cameraName", value = "Camera1",type0 = "string" },
                        { name = "viewportZorder", value = 1, type0="int"},
                        { name = "nearClipDistance", value = 1, type0="int"},
                        { name = "farClipDistance", value = 999999, type0="int"},
                        { name = "fov", value = 70, type0="int"}
                    }
                },
                {
                    className = "class vdk_physics::Collider",
                    isEnable = true,
                    id = 2,
                    initializationVariables = {
                        trigger = {name = "isTrigger", value = false, type0 = "bool"},

                        shape = {
                            name = "shapeData", 
                            value = { 
                                {name = "type", value = 0, type0 = "int"},
                                {name = "hx", value = 3, type0 = "float"},
                                {name = "hy", value = 5, type0 = "float"},
                                {name = "hz", value = 3, type0 = "float"}
                            }, 
                            type0 = "struct"
                        },           
                        
                        material = {
                            name = "materialData", 
                            value = { 
                                {name = "staticFriction", value = 0, type0 = "float"},
                                {name = "dynamicFriction", value = 0, type0 = "float"},
                                {name = "restitution", value = 0, type0 = "float"}
                            }, 
                            type0 = "struct"
                        },
                        int = {name = "collisionLayer", value = 1, type0 = "int"}
                    }
                },
                {
                    className = "class vdk_physics::RigidBody",
                    isEnable = true,
                    id = 3, 
    
                    initializationVariables = {
                        
                        float = {name = "mass", value = 10.0, type0 = "float"},
                        int = {name = "myBodyType", value = 0, type0 = "int"}, --0 es Dinamico, cualquier otro valor es Estatico
                        canUseDamping = {name = "useDamping", value = false, type0 = "bool"},
                        damping = {name = "damping", value = 0.05, type0 = "float"} --Valores no muy altos son aconsejados o la velocidad se corta abruptamente al usar addForce
                    }
                },
                {
                    className = "class PlayerMovement",
                    isEnable = true,
                    id = 4,
                    initializationVariables = {
                        { name = "movementSpeed", value = 100, type0="float"},
                        { name = "jumpStrength", value = 10, type0="float"}
                    }
                },
                {
                    className = "class PlayerCamera",
                    isEnable = true,
                    id = 5,
                    initializationVariables = {
                        { name = "sensitivityX", value = 0.3, type0="float"}
                    }
                },
                {
                    className = "class PlayerShoot",
                    isEnable = true,
                    id = 6,
                    initializationVariables = {
                        
                    }
                },
                {
                    className = "class vdk_basic_components::AudioListener",
                    isEnable = true,
                    id = 7,
                    initializationVariables = {

                    }
                },
                {
                    className = "class ChangeSceneTest",
                    isEnable = true,
                    id = 8,
                    initializationVariables = { 
                        { name = "transformReference", value = 10, type0="int"},
                        { name = "GameObjectReference", value = 4, type0="int"},
                        { name = "prefabReference", value = 0, type0="int"}
                    }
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
                        { name = "position", value = {0.0, -5.0, 0.0}, type0 = "vector", type1= "float" },
                        { name = "scale", value = {50.0, 1.0, 50.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
                    className = "class vdk_basic_components::RenderObject",
                    isEnable = true,
                    id = 11, --Identificador unico componente
                    initializationVariables = {
                        {name = "mesh", value = "Cube.mesh", type0="string"}
                    }
                },
                {
                    className = "class vdk_physics::Collider",
                    isEnable = true,
                    id = 12,
                    initializationVariables = {
                        trigger = {name = "isTrigger", value = false, type0 = "bool"},

                        shape = {
                            name = "shapeData", 
                            value = { 
                                {name = "type", value = 0, type0 = "int"},
                                {name = "hx", value = 50, type0 = "float"},
                                {name = "hy", value = 1, type0 = "float"},
                                {name = "hz", value = 50, type0 = "float"}
                            }, 
                            type0 = "struct"
                        },           
                        
                        material = {
                            name = "materialData", 
                            value = { 
                                {name = "staticFriction", value = 1, type0 = "float"},
                                {name = "dynamicFriction", value = 1, type0 = "float"},
                                {name = "restitution", value = 0, type0 = "float"}
                            }, 
                            type0 = "struct"
                        },
                        int = {name = "collisionLayer", value = 1, type0 = "int"}
                    }
                },
                {
                    className = "class vdk_physics::RigidBody",
                    isEnable = true,
                    id = 13, 

                    initializationVariables = {
                        
                        float = {name = "mass", value = 1.0, type0 = "float"},
                        int = {name = "myBodyType", value = 1, type0 = "int"}, --0 es Dinamico, cualquier otro valor es Estatico
                        canUseDamping = {name = "useDamping", value = true, type0 = "bool"},
                        damping = {name = "damping", value = 0.05, type0 = "float"} --Valores no muy altos son aconsejados o la velocidad se corta abruptamente al usar addForce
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
                        { name = "position", value = {0.0, 5.0, 0.0}, type0 = "vector", type1= "float" },
                        { name = "scale", value = {1.0, 1.0, 1.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
                    className = "class vdk_basic_components::RenderObject",
                    isEnable = true,
                    id = 21, --Identificador unico componente
                    initializationVariables = {
                        {name = "mesh", value = "Minion.mesh", type0="string"},
                        {name = "material", value = "Rojo", type0="string"}
                    }
                },
                {
                    className = "class vdk_physics::Collider",
                    isEnable = true,
                    id = 22,
                    initializationVariables = {
                        trigger = {name = "isTrigger", value = false, type0 = "bool"},

                        shape = {
                            name = "shapeData", 
                            value = { 
                                {name = "type", value = 0, type0 = "int"},
                                {name = "hx", value = 3, type0 = "float"},
                                {name = "hy", value = 5, type0 = "float"},
                                {name = "hz", value = 3, type0 = "float"}
                            }, 
                            type0 = "struct"
                        },           
                        
                        material = {
                            name = "materialData", 
                            value = { 
                                {name = "staticFriction", value = 1, type0 = "float"},
                                {name = "dynamicFriction", value = 1, type0 = "float"},
                                {name = "restitution", value = 0, type0 = "float"}
                            }, 
                            type0 = "struct"
                        },
                        int = {name = "collisionLayer", value = 1, type0 = "int"}
                    }
                },
                {
                    className = "class vdk_physics::RigidBody",
                    isEnable = true,
                    id = 23, 
    
                    initializationVariables = {
                        {name = "mass", value = 1.0, type0 = "float"},
                        {name = "myBodyType", value = 0, type0 = "int"}, --0 es Dinamico, cualquier otro valor es Estatico
                        {name = "useDamping", value = true, type0 = "bool"},
                        {name = "damping", value = 0.05, type0 = "float"} --Valores no muy altos son aconsejados o la velocidad se corta abruptamente al usar addForce
                    }
                },
                {
                    className = "class SinbadTestDance",
                    isEnable = true,
                    id = 24,
                    initializationVariables = {
                    }
                },
                {
                    className = "class vdk_basic_components::SoundEmitter",
                    isEnable = true,
                    id = 25,
                    initializationVariables = {
                        {name = "path", value = "Assets/sonidos/iceCreamTruck.wav", type0 = "string"},
                        {name = "sId", value = "0", type0 = "string"},
                        {name = "minDis", value = 1, type0 = "float"},
                        {name = "maxDis", value = 100, type0 = "float"},
                        {name = "sGroup", value = 0, type0 = "int"},
                        {name = "paused", value = false, type0 = "bool"},
                        {name = "loops", value = true, type0 = "bool"},
                        {name = "playOnAwake", value = true, type0 = "bool"}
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
        },
        {
            name = "sinbad2",
            isActive = true,
            id = 4, --Identificador unico entidad
    
            Components = {
                {
                    className = "class vdk_EC::Transform",
                    isEnable = true,
                    id = 40,
                    initializationVariables = {
                        { name = "position", value = {0.0, 5.0, 0.0}, type0 = "vector", type1= "float" },
                        { name = "scale", value = {1.0, 1.0, 1.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
                    className = "class vdk_basic_components::RenderObject",
                    isEnable = true,
                    id = 41, --Identificador unico componente
                    initializationVariables = {
                        {name = "mesh", value = "Minion.mesh", type0="string"},
                        {name = "material", value = "Rojo", type0="string"}
                    }
                }
            }
        }
    },
    Prefabs = {

    }
}