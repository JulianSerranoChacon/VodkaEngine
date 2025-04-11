using System.Collections;
using System.Collections.Generic;
using UnityEngine;

//Clase que almacena la informacion de inicializacion de los GameObject
public class GameObjectInfo : MonoBehaviour
{

    //Nombre del GameObject
    private string _name;

    //Id del GameObject mediante el cual se haran referncias al propio GameObject
    private int _id;

    //Variable que indica si el GameObject esta activo o no.
    private bool _isActive;

    //Metodo de inicializacion del GameObject, debera ser llamado antes de acceder a los datos del GameObject. Este asigna a las variables los datos tomandolos del propio Object de Unity
    public void initData(int id)
    {
        _name = gameObject.name;
        _isActive = gameObject.activeSelf;
        _id = id;
    }

    //Devuelve el nombre del GameObject
    public string getName()
    {
        return _name;
    }

    //Devuelve el Id del GameObject
    public int getId()
    {
        return _id;
    }

    //Devuelve si el GameObject esta activo o no
    public bool getActive()
    {
        return _isActive;
    }
}
