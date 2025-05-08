print(Scene.GameObjects[1].id, #(Scene.GameObjects))

function putTree(pos,myId)
    Scene.GameObjects[#(Scene.GameObjects) + 1] = {
        name = "ArbolLoko",
        isActive = true,
        id = myId,
        Components = {
            {
                className = "class vdk_EC::Transform",
                isEnable = true,
                id = myId+1,
                initializationVariables = {
                    
                    { name = "position", value = pos, type0 = "vector", type1 = "float"},
                    { name = "rotation", value = {1,0,0,0}, type0 = "vector", type1 = "float"},
                    { name = "scale", value = {1,1,1}, type0 = "vector", type1 = "float"}
                }
            },
            
            {
                className = "class vdk_basic_components::RenderObject",
                isEnable = true,
                id = myId,
                initializationVariables = {
                    
                    { name = "mesh", value = "Cube.mesh",type0 = "string"},
                    { name = "material", value = "Rojo.material",type0 = "string"}
                }
            }
        }
    }
end

putTree({math.random(-10,10),math.random(-10,10),math.random(-10,10)},21341)
putTree({2.5,3.6435,0.9},3352)