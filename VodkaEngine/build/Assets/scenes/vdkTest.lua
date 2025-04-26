Scene = {
    GameObjects = {
        {
           name = "Floor",
           isActive = true,
           id = 0,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 1,
                   initializationVariables = {

                    { name = "position", value = {0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { },type0 = "vector"}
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
                    { name = "boxCollider", value = { { name = "sizeX", value = 100,type0 = "float"},{ name = "sizeY", value = 1,type0 = "float"},{ name = "sizeZ", value = 100,type0 = "float"} }, type0 = "struct"},
                    { name = "sphereColliderRadius", value = 1,type0 = "float"},
                    { name = "capsuleCollider", value = { { name = "radius", value = 1,type0 = "float"},{ name = "halfHeight", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "collisionLayer", value = 0,type0 = "int"}
                   }
                },

                {
                   className = "class vdk_basic_components::RenderObject",
                   isEnable = true,
                   id = 3,
                   initializationVariables = {

                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "Rojo.material",type0 = "string"}
                   }
                },

                {
                  className = "class TestComponent",
                  isEnable = true,
                  id = 500,
                  initializationVariables = {
                  }
                }

            }
        },

        {
           name = "Car",
           isActive = true,
           id = 4,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 5,
                   initializationVariables = {

                    { name = "position", value = {1.098982,2.51,-0.22}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { },type0 = "vector"}
                   }
                },

                {
                   className = "class vdk_physics::Collider",
                   isEnable = true,
                   id = 6,
                   initializationVariables = {

                    { name = "isTrigger", value = false,type0 = "bool"},
                    { name = "colliderType", value =  0, type0 = "int"},
                    { name = "material", value = { { name = "staticFriction", value = 0.5,type0 = "float"},{ name = "dynamicFriction", value = 0.5,type0 = "float"},{ name = "restitution", value = 0.5,type0 = "float"} }, type0 = "struct"},
                    { name = "boxCollider", value = { { name = "sizeX", value = 1,type0 = "float"},{ name = "sizeY", value = 1,type0 = "float"},{ name = "sizeZ", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "sphereColliderRadius", value = 1,type0 = "float"},
                    { name = "capsuleCollider", value = { { name = "radius", value = 1,type0 = "float"},{ name = "halfHeight", value = 1,type0 = "float"} }, type0 = "struct"},
                    { name = "collisionLayer", value = 0,type0 = "int"}
                   }
                },

                {
                   className = "class vdk_physics::RigidBody",
                   isEnable = true,
                   id = 7,
                   initializationVariables = {

                    { name = "rigidbodyType", value =  0, type0 = "int"},
                    { name = "mass", value = 1,type0 = "float"},
                    { name = "useDamping", value = true,type0 = "bool"},
                    { name = "damping", value = 0.5,type0 = "float"},
                    { name = "damping", value = 0.5,type0 = "float"}
                   }
                }

            }
        },

        {
           name = "Camera",
           isActive = true,
           id = 8,
           Components = {
                {
                   className = "class vdk_EC::Transform",
                   isEnable = true,
                   id = 9,
                   initializationVariables = {

                    { name = "position", value = {0.7689821,11.7,-17.7}, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {0.9853964,0.1702764,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"},
                    { name = "children", value = { },type0 = "vector"}
                   }
                },

                {
                   className = "class vdk_basic_components::CameraComponent",
                   isEnable = true,
                   id = 10,
                   initializationVariables = {

                    { name = "cameraName", value = "MainCamera",type0 = "string"},
                    { name = "fieldOfView", value = 60,type0 = "float"},
                    { name = "aspectRatio", value = 1.777778,type0 = "float"},
                    { name = "nearClipDistance", value = 0.1,type0 = "float"},
                    { name = "farClipDistance", value = 1000,type0 = "float"}
                   }
                }

            }
        }


    }
}
