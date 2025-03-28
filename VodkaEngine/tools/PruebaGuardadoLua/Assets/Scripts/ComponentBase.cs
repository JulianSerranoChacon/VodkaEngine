using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class ComponentBase : MonoBehaviour
{

    private string _className;

    private bool _isEnable;

    private int _id;

    private void Start()
    {
        
        _className = this.GetType().Name;

        _isEnable = this.enabled;

        _id = SaverManager.Instance.getId();

    }

}


//TODO: GetID para los serializefield