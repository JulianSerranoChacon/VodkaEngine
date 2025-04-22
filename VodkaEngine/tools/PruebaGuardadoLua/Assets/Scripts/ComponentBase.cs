using System.Collections;
using System.Collections.Generic;
using UnityEngine;

//Clase base de la que deben heredar todos los componentes. Esta incluye las variables y metodos principales de dichos Componentes.
public class ComponentBase : MonoBehaviour
{

    //. La mayoria son vdk_basic_components, por lo que se pone por defecto.
    [Tooltip("namespace al que pertenece el componente, no hace falta poner \"::\", si esta vacio se ignora ")] 
    [SerializeField]
    protected string _compNamespace = "vdk_basic_components";

    //Nombre de la clase del componente, esto incluye class + el modulo del que viene + nombre del Componente.
    private string _className;

    //Indica si el componente esta activo al iniciar la escena o no.
    private bool _isEnable;

    //Id del componente mediante el cual se manejaran todas las referencias a este.
    private int _id;

    //Metodo virtual de inicializacion de los componentes. Inicializa las variables tomando los datos del propio componente de Unity, a excepcion del id que debe ser pasado.
    public virtual void initData(int id)
    {

        string[] trueName = this.GetType().Name.Split('_');


        //si no hay namespace
        if(_compNamespace.Length == 0)
        {
            _className = "class " + trueName[1];
        }
        else// si hay namespace
        {
            _className = "class " + _compNamespace + "::" + trueName[1];
        }
        
        
        _isEnable = gameObject.activeSelf;
        _id = id;

    }

    //Devuelve el nombre de clase del componente
    public string getClassName()
    {
        return _className;
    }

    //Devuelve si el componente esta activado o no
    public bool getEnable()
    {
        return _isEnable;
    }

    //Devuelve el Id del componente
    public int getId()
    {
        return _id;
    }

}
