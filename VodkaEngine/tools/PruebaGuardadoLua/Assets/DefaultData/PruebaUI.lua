Scene = {
    GameObjects = {
        {
           name = "GameObject1",
           isActive = true,
           id = 9,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 10,
                   initializationVariables = {

                    { name = "position", value = {8.46,2.82,-6.05}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { -1 },type0 = "vector", type1 = "int"}
                   }
                }

            }
        },

        {
           name = "GameObject2",
           isActive = true,
           id = 11,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 12,
                   initializationVariables = {

                    { name = "position", value = {-0.2091579,2.660538,3.74}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0.9999025,0.009163939,1.664752E-09,-0.01053735}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { -1 },type0 = "vector", type1 = "int"}
                   }
                },

                {
                   className = "class ChangeSceneTest",
                   isEnable = true,
                   id = 13,
                   initializationVariables = {

                    { name = "transformReference", value =  10, type0 = "int"},
                    { name = "GameObjectReference", value =  9, type0 = "int"},
                    { name = "prefabReference", value =  3, type0 = "int"}
                   }
                }

            }
        },

        {
           name = "Cube",
           isActive = true,
           id = 14,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 15,
                   initializationVariables = {

                    { name = "position", value = {8.22,2.82,6.05}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { -1 },type0 = "vector", type1 = "int"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 16,
                   initializationVariables = {

                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "Rojo.material",type0 = "string"}
                   }
                }

            }
        },

        {
           name = "Cube (1)",
           isActive = true,
           id = 17,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 18,
                   initializationVariables = {

                    { name = "position", value = {44.98,2.82,-2.9}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { -1 },type0 = "vector", type1 = "int"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 19,
                   initializationVariables = {

                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "Rojo.material",type0 = "string"}
                   }
                }

            }
        },

        {
           name = "Camera",
           isActive = true,
           id = 20,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 21,
                   initializationVariables = {

                    { name = "position", value = {28.6,1.5,-10.2}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0.6024422,-0.03601405,0.792021,-0.09202798}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { -1 },type0 = "vector", type1 = "int"}
                   }
                },

                {
                   className = "class vdk_basic_components::CameraComponent",
                   isEnable = true,
                   id = 22,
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
           name = "GameObjectUI",
           isActive = true,
           id = 23,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 24,
                   initializationVariables = {

                    { name = "position", value = {0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { -1 },type0 = "vector", type1 = "int"}
                   }
                },

                {
                   className = "class vdk_basic_components::ImageComponent",
                   isEnable = true,
                   id = 25,
                   initializationVariables = {

                    { name = "posX", value = 0.3,type0 = "float"},
                    { name = "posY", value = 0.3,type0 = "float"},
                    { name = "width", value = 0.2,type0 = "float"},
                    { name = "height", value = 0.2,type0 = "float"},
                    { name = "name", value = "Prueba1",type0 = "string"},
                    { name = "material", value = "MinionMat",type0 = "string"}
                   }
                }

            }
        }

    }
}


