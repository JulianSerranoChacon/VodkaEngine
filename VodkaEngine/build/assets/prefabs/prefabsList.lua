Scene = {

    GameObjects = {
        {
            name = "prefab",
            isActive = true,
            id = 0, --Identificador unico entidad
    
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
 
}