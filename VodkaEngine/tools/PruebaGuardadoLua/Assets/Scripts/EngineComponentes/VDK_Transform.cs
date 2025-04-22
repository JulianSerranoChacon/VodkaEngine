using UnityEngine;

[DisallowMultipleComponent]
public class VDK_Transform : ComponentBase
{
    [Header("Transform de VDK, sincroniza con el transform de Unity")]

    
    public float[] position = new float[3]{0,0,0};
    
    public float[] rotation = new float[4]{1,0,0,0};
    
    public float[] scale = new float[3]{1,1,1};

    public GameObject[] children;

    public override void initData(int id)
    {
        _compNamespace = "vdk_EC";

        children = new GameObject[transform.childCount];

        for(int i = 0; i < transform.childCount; i++)
        {
            children[i] = transform.GetChild(i).gameObject;
        }

        base.initData(id);
    
    }

}
