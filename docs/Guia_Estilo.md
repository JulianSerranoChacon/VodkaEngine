# GUIA DE ESTILO

## 1. Lenguaje

Se usará el inglés para nombres de clases, métodos, funciones y variables junto a todo lo referente a la programación
Se usará el español para los comentarios, no obstante se evitaran caracteres especiales comunes al lenguaje, mediante omisión o sustitución:
Tildes: total omisión de estas
**…**: se sustituirá por etc.
**Ñ**: se sustituirá por ny

## 2. Comentarios del código

Para los comentarios externos al interior de las funciones y métodos usaremos el formato doxygen `/***/` ya que nos permitirá generar una página donde poder leer la documentación de la API del motor de manera más fácil. Los comentarios se harán en el archivo .h de la clase

### Cómo comentar para que doxygen lo reconozca:

#### Comentarios de Función:

```
/**

* @brief Suma dos números enteros.
* 
* Esta función toma dos números enteros y devuelve su suma.
* 
* @param a Primer número entero.
* @param b Segundo número entero.
* @return La suma de los dos números.
  */
  int sumar(int a, int b) {
  return a + b;
  }
```

#### Comentarios de Clase:

```CPP
  /**
* @brief Una clase de ejemplo.
* 
* Esta clase es un ejemplo de cómo documentar una clase con Doxygen.
  */
  class Ejemplo {
  public:
  /**

  * @brief Constructor por defecto.
    */
    Ejemplo();

  /**

  * @brief Imprime un mensaje.
  * 
  * @param mensaje El mensaje a imprimir.
    */
    void imprimir(const std::string& mensaje);
    };
    Comentarios de Variable:
    int contador; /**< Contador global para el número de instancias. */
```

### Comentar dentro de métodos/funciones:

Comentarios de variables locales:

```CPP
//Contador para la repetición del bucle while encargado de…
int n
```

Comentarios para indicar final de estructura: estos solo se realizaran en caso de un gran número de estructuras anidadas que puedan conllevar confusión.

```CPP
while(...){
…
} //WHILE
```

Comentarios para definir bloque de código complejo:

```CPP
/*
*Este código sirve para…
*Qué hace mediante el uso de…
*Con el objetivo final de…
*/
while(){
…
}
```

## 3. Espaciado

El espacio que se reservara seguirá el siguiente criterio:

- **Espaciado entre variables de clase**: se definirá una variable por línea, sin dejar ningún espacio entre ellas
- **Espaciado entre métodos**: Entre los distintos métodos se dejará un espacio de una línea respecto al método siguiente o en su defecto el inicio del comentario del método siguiente.
- **Espaciado entre estructuras**: Se dejará un espacio de una línea entre los fragmentos de instrucciones que no estén relacionados entre sí.
- **Espaciado dentro de estructuras**: la siguiente línea tras una apertura de `{` añadirá un nivel de indentación a excepción de los espacios de nombres
- **Espaciado por rebase de caracteres**: si una línea rebasa los 100 caracteres esta se dividirá, dejando en la segunda tanto espacio a la izquierda como espacio hubiera al inicio de la declaración de dicha parte. Por ejemplo:

```CPP
miMetodo(int a, int b,
		int c)
```

- **Espaciado entre caracteres**: se dejará un espacio en blanco entre cada caracter de operación y los valores y variables, por ejemplo:

```CPP
a = b + 2
```

- **Espaciado en ()**: no se dejará ningún espacio entre el nombre de la estructura y el () que la conforma.

## 4. Llaves

Las llaves que conforman el inicio de ciertas estructuras seguirán el siguiente criterio:
La llave inicial se colocará en la misma línea que la declaración de la estructura y la final se colocará en una línea posterior.
Entre las llaves y el código en el interior de una estructura se dejará una línea de espaciado con ambas.
En caso de que una estructura solo cuente con una línea en su interior se omitirá el uso de llaves y se pondrá el código en una línea inferior a la declaración con un espacio de un tab respecto a ella.

## 5. Nomenclaturas

Todos los nombres (de cualquier tipo de datos) deberán tener significado, prohibido nombrar variables “cosa”, los nombres deben ser descriptivos y ayudar a entender el código.

### Convenciones de nombres

- **Variables locales**: *lower camelcase*  `int unNumero = 0;`
- **Variables privadas/protegidas de clase**: _ + *lower camelcase* `int _unNumero = 0;`
- **Clases/Structs**: *upper camelcase* `class UnaClase{...}`
- **Funciones**: *lower camelcase* `void miFuncion(){...}`
- **Namespaces**: *lower snake case* `namespace vodka_render{...}`
- **Constantes, enums y macros**: *upper snake case*
  - `const int WINDOW_WIDTH = 1080`
  - `enum class eMiEnum { TIPO_UNO, TIPO_DOS,TIPO_TRES };`
  - `#define MAX_LIFES 3`

### Nombres cortos aceptables:

No obstante se pueden utilizar caracteres para variables de uso común
índices: i, j, k.
contadores: n
iteradores: it

### Nombres de archivo(código, recursos…)

- **Archivos de código**: si son archivos de clase, usarán el propio nombre de clase(MiClase.h/MiClase.cpp) con el mismo formato (*upper camelcase*). Si no son archivos de clase, deberán tener un nombre descriptivo de su contenido
- **Archivos de recursos**: se usará el formato snake case (*mi_foto_chula.png*), para todos los tipos de archivos (*.mp3 , .png , …*)

## 6. Variables y Estructuras

### Uso de variables

Siempre que se pueda se inicializarán las variables locales una vez declaradas.

Respecto a las variables empleadas para estructuras de iteración se anima a realizar la declaración del iterador dentro de la declaración del bucle. Para así poder utilizar el mismo nombre de variable en bucles distintos consecutivos (no anidados)

```CPP
while(int i=0){
    …
    i++;
}
```

En la medida de lo posible evitar el uso de variables globales o constantes, solo usarlas con causa justificada.

### Uso de enum

Se usará `enum class` para definir los distintos enums dentro del código

Esto debido a que nos evita conflictos de nombre, nos ayudará a tener el código más legible y además se recomienda su uso desde su implementación en el estándar de C++11

### Smart pointers

No se usarán smart pointers, teniendo nosotros el control completo de la creación y liberación de memoria, `new/delete` explícito, siendo responsabilidad del programador liberar la memoria en el momento deseado.

## 7. Clases

### Uso de clases y structs

Se usarán structs para cualquier objeto que se encargue únicamente de almacenar datos(sin ningún tipo de método). Si se necesita implementar métodos, se usarán clases

### Uso de herencia

Se usará la herencia que sea necesaria (private/protected/public) en cada caso, según las necesidades de la arquitectura, pero por lo general se suele usar public, en casos donde sea necesario usar otro tipo de herencia, comentar y justificar su uso.

### Orden de métodos/atributos de las clases

Los atributos de las clases se expondrán en orden de accesibiliad a los miembros de la calse por otra externa, vease de lo más publico a los más privados (public/protected/private). Dentro de cada uno de los bloques se escribirá en orden:

1. La constructora
2. Getters
3. Setters
4. El resto de métodos
5. Variables.

### Uso de funciones virtuales

Se recomienda muy fuertemente el uso de las palabras reservadas “override” y “final” para indicar respectivamente, cuando una función virtual sobreescribe a una función de una clase padre y cuando una función no será sobreescrita por clases hijas.

**Recordatorio**: los destructores de clases que tendrán clases hijas, deben ser siempre `virtual`, de lo contrario puede haber MEMORY LEAKS.

## 8. Cabeceras y Directivas

### Directiva para evitar la inclusión múltiple

Se utilizará la directiva `#ifndef/#define/#endif` en lugar de la `#pragma` once en las clases ya que es un formato estandarizado soportado por todos los IDEs cosa que no sucede con la directiva `#pragma`

### `#include`

El fichero `.cpp` contiene la mayoría de los includes, dejando al `.h` con los mínimos necesarios.
Se evitará emplear cabeceras de inclusión generales de las librerías. En su lugar se usarán includes específicos. Vease evitar `#include<SDL.h>` en favor de `#include<SDL_main.h>`

Exceptuando los casos en los cuales se necesite incluir un `.h` para la implementación de alguna función en otro `.h`, se priorizará el uso de *forward declaration*.

### Orden de inclusiones

El orden de las inclusiones junto a los símbolos para su inclusión será el siguiente:

1. cabeceras de librerías de C/C++. `<>`
1. cabeceras de librerías externas (OGRE, PHYSIX, SDL ...). `<>`
1. cabeceras de archivo de proyecto (nuestras propias clases). `“”`
1. defines necesarios
1. los alias (using que hagan falta)

Entre cada bloque indicado en el orden de inclusiones se añadirá **obligatoriamente** al menos un salto de línea para facilitar la diferenciación.

Es usar `<>` solo para inclusiones de código que no sea generado por nosotros y `“”` para el que sí, de esta forma nos será más fácil poder saber y reconocer de donde proceden las dependencias

Es recomendable añadir comentarios en las inclusiones siempre que ayuden a la legibilidad del código y a la comprensión de las dependencias del fichero.

### Uso de `#region`

Se hará uso del `#region` dentro del código para agrupar metodos y funciones del mismo, siguiendo el criterio de:

- Agrupar métodos y funciones que compartan una misma finalidad y/o estructura, por ejemplo los setters o los getters
- Agrupar métodos y funciones que actúan sobre una misma variable o estructura dentro de una clase, por ejemplo todos los métodos que accedan y editen una lista dentro de una clase.
  El uso de #region NO sustituye al comentado del código, es sólo una ayuda más.

El empleo de la directiva `#region` es con la intención de facilitar la estructuración del código

### Uso de alias `using aliasName = original name;`

Se realizará en el ámbito en el que se vayan a usar las variables con el alias, es decir, si se usa para variables o métodos de la clase, que vayan a ser consultados desde fuera, deberán ir en el `.h` (siempre que sea dentro de una clase y no en el scope global), si se usa para facilitar implementaciones internas de la clase, pueden ir en el `.cpp`

## 9. `namespace`

### Uso de `using namespace`

Queda totalmente prohibido usar “using namespace = …” en los ficheros `.h`.

En los ficheros `.cpp`, se permite su uso, siempre y cuando esté bien comentado y teniendo mucho cuidado de no generar conflictos de nombres.

### Uso de `namespace`

Usar al menos 1 namespace por módulo, dependiendo del módulo puede ser necesario usar más namespaces internos.

Los namespaces deberán usarse en los .h así como en los .cpp que contengan implementación de código dentro del namespace

### Indentación en `namespace`

No indendar namespaces: El código dentro del namespace no tendrá otro nivel de indentación. Esto se hace ya que la gran parte del código estrá dentro de un namespace y añade un nivel de identación que no aporta a la legibilidad del código.

## 10. Implementación en `.h`

Se realizan implementaciones en los .h sólo cuando sea estrictamente necesario, por lo general las implementaciones deben ir en los .cpp.

Se permite esta práctica en los siguientes casos especiales, en los cuales además se debe acompañar de la directiva inline:
Getters y setters
Métodos simples de menos de 5 líneas no recursivos

En cuanto a los métodos simples , no se usará en métodos recursivos, que cuenten con un switch o con un bucle, ya que en estos casos es ineficiente para el compilador.

## 11. Macros

### Uso de macros

Se evitará lo máximo posible el uso de las macros, excepto en casos en los que sea estrictamente necesario.

Se toma como referencia la [guia de estilo de C++ de google](https://google.github.io/styleguide/cppguide.html#Friends) realizando ciertas modificaciones que se ajustan al desarrollo de videojuegos

## 12. Singletons

Ejemplo de codigo de singletons basico:

Nota: init() y close() pueden lanzar excepciones en su creacion/liberacion de recursos segun el caso.

``` cpp
//.h

class SingletonClass{

private: 

  //constructor y destructor privados, es singleton
  SingletonClass() = default;
  ~SingletonClass() = default;

  //inicialiazado en el cpp
  static SingletonClass* _instance;


public:
  
  /**
  * @brief devuelve la instancia del singleton, si no hay, devuelve nullptr
  */
  static SingletonClass* getInstance();

  /**
  * @brief crea la instancia y los recursos que necesite el singleton
  */
  static void init();

  /**
  * @brief destruye la instancia y libera los recursos que se hayan usado
  */
  static void close();

}

```


``` cpp
//.cpp

//inicializacion en nullptr
SingletonClass* SingletonClass::_instance = nullptr;


SingletonClass* SingletonClass::getInstance()
{
  return _instance;
}

void SingletonClass::init()
{
  if (_instance == nullptr) {
      _instance = new SingletonClass();

      //inicializaciones necesarias...
  
  }
}

void SingletonClass::close()
{
  if (_instance != nullptr) {

      //liberaciones necesarias...


      delete _instance;
      _instance = nullptr;
  } 
}


```
