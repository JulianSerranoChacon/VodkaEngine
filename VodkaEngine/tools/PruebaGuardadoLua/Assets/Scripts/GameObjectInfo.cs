using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class GameObjectInfo : MonoBehaviour
{

    [SerializeField] private bool _autoComplete = false;

    [SerializeField] private string _name;

    [SerializeField] private int _id;

    [SerializeField] private bool _isActive;

    // Start is called before the first frame update
    void Start()
    {
        if (_autoComplete)
        {

            _name = gameObject.name;

            _isActive = gameObject.activeSelf;

            _id = SaverManager.Instance.getId();

        }
    }

    // Update is called once per frame
    void Update()
    {
        
    }
}
