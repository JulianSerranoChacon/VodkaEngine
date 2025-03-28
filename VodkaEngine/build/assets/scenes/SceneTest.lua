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
                        { name = "position", value = {0.0, 0.0, 300.0}, type0 = "vector", type1= "float" }
                    }
                },
                {
                    className = "class vdk_basic_components::CameraComponent",
                    isEnable = true,
                    id = 1,
                    initializationVariables = {
                        
                    }
                }
            }
        },
        {
            name = "simbad",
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
        }
    },
    Prefabs = {

        MyPrefab = {

            name = "MyPrefab",
            id = 3 --Habria que hardcodear el id, no creo
            
        }

    }
    

}
