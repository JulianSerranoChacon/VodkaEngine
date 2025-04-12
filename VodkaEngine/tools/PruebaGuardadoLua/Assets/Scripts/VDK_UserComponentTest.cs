using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class VDK_UserComponentTest : ComponentBase
{

    public SerializableDictionary<string, int> mapExample = new SerializableDictionary<string, int>(new List<PairKeyValue<string, int>>
    {
        new PairKeyValue<string, int>("uno", 1),
        new PairKeyValue<string, int>("dos", 2)
    });

}
