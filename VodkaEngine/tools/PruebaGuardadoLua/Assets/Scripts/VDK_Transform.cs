using UnityEngine;

[DisallowMultipleComponent]
public class VDK_Transform : ComponentBase
{
    [Header("Transform de VDK, sincroniza con el transform de Unity")]

    
    public float[] position = new float[3]{0,0,0};
    
    public float[] rotation = new float[4]{0,0,0,1};
    
    public float[] scale = new float[3]{1,1,1};

}
