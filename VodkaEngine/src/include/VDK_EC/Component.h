#pragma once

#ifndef COMPONENT_H
#define COMPONENT_H

//incluir macros de exportacion/importacion
#include "Defs.h"

#include "Serializable.h"

#include "VDK_Object.h"

/* Macro para declarar referencias sin poner "= Refecente<T>(this)"
* Resulta un poco incomodo usar la macro porque cambia la forma de declarar variables
* T (type) name (attribute name)
#ifndef VDK_REF_DECL(T, name, ...)
#define VDK_REF_DECL(T,name) \
Reference<T> name = Reference<T>(this); 
#endif
*/


//forward declaration para los metodos de gestion de colisiones
namespace vdk_physics {

	struct Collision;
}



namespace vdk_EC {


//forward declaration
class GameObject;
class Scene;


/**
* @class Component
* @brief clase principal de la que heredaran todos los componentes
*/
VDK_API class Component : public Serializable , public VDK_Object{

public:

	#pragma region Reference wrapper

	/**
	* @brief Clase base de la que heredan las referencias a objetos VDK
	* 
	* Implementa un metodo protected registerReference para registrar una referencia en el ultimo componente
	* creado, este metodo lo llamaran todos los hijos en su constructora y en su constructora por copia
	*/
	class ReferenceVDK_Object {

	public:

		//constructor default
		ReferenceVDK_Object() {};

		//constructor por copia, vacio
		ReferenceVDK_Object(const ReferenceVDK_Object & other) {}

	protected:

		//metodo para registrar la referencia en el ultimo componente creado
		void registerReference(ReferenceVDK_Object* ref) {

			//garantizamos que lastComponent no es nullptr
			if (UID_Manager::getLastComponentCreated() == nullptr) {

				//TODO: Manejar el error

				//de momento no hacemos nada, posiblemente podriamos lanzar una excepcion o notificar de alguna manera 
				return;
			}

			UID_Manager::getLastComponentCreated()->_references.push_back(ref);
		}

		virtual VDK_Object* getVDK_Object() {
			return nullptr;
		}

	protected:

		virtual void setVDK_Object(VDK_Object* object) {
		
		}

		friend Scene;


	};
	

	/**
	* @brief Clase template wrapper de referencias a GameObjects o a Components
	* 
	* Contiene un puntero al tipo en concreto que se quiera referenciar y sobrecarga varios operadores 
	* para facilitar el uso de la clase
	* 
	* El objetivo principal de esta clase es garantizar que en la instanciacion de prefabs y en la clonacion de objetos
	* las referencias de componentes a cualquier VDK_Object,siga la siguiente regla:
	* -Si es una referencia "interna" es decir, el VDK_Object apuntado pertenece al prefab/GameObject original, la referencia se modificara
	* para apuntar al nuevo VDK_Object, es decir el del nuevo objeto creado
	* -Si es una referencia "externa" es decir, el VDK_Object apuntado esta "fuera" del prefab/GameObject original 
	* (en realidad solo aplica a GameObject ya que los prefabs no pueden tener referencias "externas"), la referencia se conservara 
	* como la original, es decir, seguira apuntando al objeto externo
	* 
	* Se debe usar sin punteros, la propia clase ya encapsula un puntero, una declaracion ejemplo seria:
	* Reference<MyComponent> myComponent;
	* 
	* Por comodidad, se recomienda usar esta clase SIEMPRE en lugar de usar directamente punteros a otros VDK_Object, ya que sino, la clonacion
	* no seguira las reglas anteriores y se pueden dar comportamientos "no intiutivos"/"no esperados" con la copia de referencias.
	* 
	* Sin embargo, si la eficiencia es la maxima prioridad, se puede no utilizar esta clase y usar directamente los punteros 
	* (el programador tendra que asegurarse de que la clonacion no le da problemas), o usar solo esta clase para variables que sea seguro
	* que tendran referencias "internas", o mejor dicho, no usar la clase solo para las variables que se asegura que solo tendran referencias "externas"
	* 
	* @note no se permite declarar una referencia a la propia clase de la forma indicada anteriormente
	* Si se intenta hacer dentro de por ejemplo ShootComponent.h, declarar una variable : Reference<ShootComponent> shootComponent;
	* Dara un error de compilacion, en estos casos (bastante poco comunes), se deberia declarar: Reference<ShootComponent>* shootComponent;
	* Sin embargo no se garantiza que la gestion de esa referencia al clonar un objeto sea "lo esperado" como con el resto de referencias,
	* si por algun motivo el usuario esta obligado a crear una referencia asi a mano, se recomienda no usar la clase Reference y en su lugar
	* gestionar manualmente la asignacion de referencias (p.e: asignandolas desde el awake/start)
	* 
	*/
	template<typename T>
	class Reference : public ReferenceVDK_Object{

	private:

		//puntero al objeto en si
		T* _ptr = nullptr;

	public: 

		//garantizamos que el template solo se usa con tipos que hereden de VDK_Object
		static_assert(std::is_base_of_v<VDK_Object, T>, "T debe heredar de VDK_Object");


		//constructor default, rara vez se asignara ptr en la constructora, pero por si acaso
		Reference(T* ptr = nullptr) {

			//asignar prt 
			_ptr = ptr;

			//agregar la referencia a la lista de referencias del componente
			registerReference(static_cast<ReferenceVDK_Object*>(this));
		}

		//constructor por copia, igual que el constructor por defecto, para que se llame a registerReference
		Reference(const Reference<T>& other) {

			//asignar prt 
			_ptr = other._ptr;
			

			//agregar la referencia a la lista de referencias del componente
			registerReference(static_cast<ReferenceVDK_Object*>(this));
		}

		#pragma region Sobrecarga de operadores


		// Operador de asignación desde T*
		//permite: reference = T*;
		Reference& operator=(T* ptr) {
			_ptr = ptr;
			return *this;
		}

		//Asignar Reference con Reference 
		Reference& operator=(const Reference& other) {
			_ptr = other._ptr;
			return *this;
		}

		// permite usar reference donde se espera T*
		// permite: T* v = reference
		operator T* () const {
			return _ptr;
		}

		// permite usar reference-> como si fuera el _ptr
		T* operator->() const {
			return _ptr;
		}

		// permite: T& v = *reference
		T& operator*() const {
			return *_ptr;
		}



		#pragma region Operadores de comparacion

		//comparacion Reference con Reference
		bool operator==(const Reference& other) const {
			return _ptr == other._ptr;
		}

		//comparacion Reference con T*
		bool operator==(T* ptr) const {
			return _ptr == ptr;
		}

		//comparacion Reference con Reference
		bool operator!=(const Reference& other) const {
			return _ptr != other._ptr;
		}

		//comparacion Reference con T*
		bool operator!=(T* ptr) const {
			return _ptr != ptr;
		}

		#pragma endregion


		//para usar : if(reference) 
		explicit operator bool() const {
			return _ptr != nullptr;
		}

		#pragma endregion

		#pragma region Metodos

		//para resetear el puntero, equivalente a hacer: reference = nullprt;
		void reset() {
			_ptr = nullptr;
		}

		//para saber si esta apuntando a algo que no sea nullptr
		bool isValid() const {
			return _ptr != nullptr;
		}

		//devuelve el puntero T* _ptr
		T* get() const {
			return _ptr;
		}


		VDK_Object* getVDK_Object() override {

			return _ptr;
		}

		//condicional para cambiar el tipo del argumento, para evitar que una referencia normal haga referencia a un prefab
		//asi solo las referencias const pueden hacer referencia un prefab
		using ArgType = typename std::conditional<
			std::is_const<T>::value,
			const VDK_Object*,
			VDK_Object*
		>::type;


		virtual void setVDK_Object(VDK_Object* object) override {

			_ptr = dynamic_cast<T*>(object);
		}

		#pragma endregion

	};

	#pragma endregion


	#pragma region add/remove/get/has component

	//TEMPLATES PARA COMPONENTES
	//Se declaran en el scene.h ya que ahi se gestiona las listas de componentes
	//se declaran inline ya que son bastante sencillos
	//NOTA: agregados en component simplmente por comodidad, delegan la llamada en los metodos de GameObject
	//no agregamos el resto de metodos de GameObject ya que conviene saber que los estas llamando explicitamente en una instancia de un GameObject

	/**
	* @brief agrega un componente al GameObject , llama a awake() y start() del componente
	*/
	template<typename T, typename ...Ts>
	inline T* addComponent(Ts &&... args);

	/**
	* @brief quita un componente del GameObject, llama a onDisable() y onDestroy() del componente
	*/
	template<typename T>
	inline void removeComponent();

	/**
	* @brief devuelve el puntero al componente si el GameObject lo tiene, nullptr en otro caso
	*/
	template<typename T>
	inline T* getComponent();

	/**
	* @brief devuelve true si el GameObject tiene el componente, false en otro caso
	*/
	template<typename T>
	inline bool hasComponent() const;

	//versiones con string en lugar de templates
	//declarados en el scene.h para poder usar inline

	/**
	* @brief agrega un componente al GameObject , llama a awake() y start() del componente
	*/
	inline Component* addComponent(std::string const& typeName);

	/**
	* @brief quita un componente del GameObject, llama a onDisable() y onDestroy() del componente
	*/
	inline void removeComponent(std::string const& typeName);

	/**
	* @brief devuelve el puntero al componente si el GameObject lo tiene, nullptr en otro caso
	*/
	Component* getComponent(std::string const& typeName);

	/**
	* @brief devuelve true si el GameObject tiene el componente, false en otro caso
	*/
	inline bool hasComponent(std::string const& typeName) const;


	#pragma endregion


	#pragma region Metodos bucle principal 


	/** 
	* @brief se llama 1 sola vez al crear el componente, en el instante en el que se crea (despues de todas las asignaciones de referencias)
	*/
    VDK_API virtual void awake() {};

	/**
	* @brief se llama 1 sola vez al crear el componente (despues de todos los awake)
	*/
    VDK_API virtual void start() {};

	/**
	* @brief se llama todos los frames
	*/
    VDK_API virtual void update() {};

	/**
	* @brief se llama todos los frames, (despues de todos los update)
	*/
    VDK_API virtual void lateUpdate() {};
	
	/**
	* @brief se llama cada un intervalo fijo de tiempo FIXED_DELTA_TIME, al inicio del frame antes que update
	*/
    VDK_API virtual void fixedUpdate() {};

	/**
	* @brief se llama cuando el componente pasa a la lista de componentes que se ejecutan (las veces que ocurra)
	* 
	* si el componente se crea activo, se llama despues de el start
	*/
    VDK_API virtual void onEnable() {};

	
	/**
	* @brief se llama cuando el componente pasa a la lista de componentes que no se ejecutan (las veces que ocurra)
	* 
	* si el componente no se crea activo, NO se llama al inicio
	* se llama antes de onDestroy , cuando se destruye el objeto
	*/
    VDK_API virtual void onDisable() {};

	/**
	* @brief se llama cuando se destruye el componente, puede ocurrir al usar remove component o cuando se destruye el objeto o escena a la que pertenecen
	* 
	* se llama despues de onDisable en la llamada a Destroy
	* 
	* @note no se recomienda llamar a instantiate() en este metodo , ya que puede tener un comportamiento inesperado 
	* a la hora de destruir las escenas. Los objetos que se instancien en el onDestroy() que es llamado al destruir una escena,
	* seran creados por el motor, y se llamara a su awake/start/enable , pero no se llamara a su onDisable() ni a onDestroy(), lo cual puede provocar memory
	* leaks si el usuario usaba esos metodos para borrar recursos. Como norma general, mejor no instanciar objetos en onDestroy(), pero si
	* es estrictamente necesario, instanciar objetos que no dependan de llamar a su propio onDisable() ni onDestroy() para liberar memoria
	* 
	*/
    VDK_API virtual void onDestroy() {};

	/**
	* @brief metodo que se llama cuando un objeto cambia de escena, es llamado al final del frame
	*/
	VDK_API virtual void onSceneChange(const Scene* newScene) {};


	#pragma endregion


#pragma region Metodos gestion de colisiones

	/**
	* @brief metodo para gestionar colisiones, en NINGUN caso guardar una copia 
	* 
	* del puntero collision, puesto que sera destruido despues de llamar a este metodo, 
	* si se necesita copiar la informacion, crear una copia del objeto, pero nunca del puntero
	*/
	VDK_API virtual void onCollisionEnter(const vdk_physics::Collision* collision) {};

	/**
	* @brief metodo para gestionar colisiones, en NINGUN caso guardar una copia
	*
	* del puntero collision, puesto que sera destruido despues de llamar a este metodo,
	* si se necesita copiar la informacion, crear una copia del objeto, pero nunca del puntero
	*/
	VDK_API virtual void onCollisionExit(const vdk_physics::Collision* collision) {};

	/**
	* @brief metodo para gestionar colisiones, en NINGUN caso guardar una copia
	*
	* del puntero collision, puesto que sera destruido despues de llamar a este metodo,
	* si se necesita copiar la informacion, crear una copia del objeto, pero nunca del puntero
	*/
	VDK_API virtual void onTriggerEnter(const vdk_physics::Collision* collision) {};

	/**
	* @brief metodo para gestionar colisiones, en NINGUN caso guardar una copia
	*
	* del puntero collision, puesto que sera destruido despues de llamar a este metodo,
	* si se necesita copiar la informacion, crear una copia del objeto, pero nunca del puntero
	*/
	VDK_API virtual void onTriggerExit(const vdk_physics::Collision* collision) {};


#pragma endregion


	/**
	* @brief devuelve el gameObject que contiene este componente
	*/
    VDK_API virtual GameObject *getGameObject() final { return _gameObject; }


	
	//se declara en el scene ya que se puede llamar a OnEnable/OnDisable
	/**
	* @brief cambia el estado de enabled del componente, puede llamar a onEnable/onDisable
	*/
    VDK_API void setEnabled(bool b);
	
	/**
	* @brief consulta si el componente esta enabled
	*/
    VDK_API virtual inline bool isEnabled() const final { return _enabled; }

	/**
	* @brief metodo virtual para hacer clonaciones de los componentes,
	*	
	* cada componente debera sobreescribirlo para que las clonaciones de GameObjects y Componentes.
	* Este metodo se llama al ejecutar un instantiate de un objeto/prefab
	*/
	VDK_API virtual Component* clone() const {
		return new Component(*this);
	}


	/**
	* @brief instancia una copia de un objeto , copiando todos sus componentes y toda su jerarquia 
	* 
	* En el instante en el que se llama se ejecutan awake, start y onEnable (si corresponde), de todos 
	* los componentes del GameObject, sin embargo, el update y resto de funciones correspondientes al 
	* bucle principal de juego, se comienzan a ejecutar el siguiente frame
	* 
	* @note no se recomienda llamar a este metodo en el onDestroy() de los componentes, ya que puede tener un comportamiento inesperado 
	* a la hora de destruir las escenas. Los objetos que se instancien en el onDestroy() que es llamado al destruir una escena,
	* seran creados por el motor, y se llamara a su awake/start/enable , pero no se llamara a su onDisable() ni a onDestroy(), lo cual puede provocar memory
	* leaks si el usuario usaba esos metodos para borrar recursos. Como norma general, mejor no instanciar objetos en onDestroy(), pero si
	* es estrictamente necesario, instanciar objetos que no dependan de llamar a su propio onDisable() ni onDestroy() para liberar memoria
	*/
	VDK_API inline GameObject* instantiate(GameObject* original);

protected:

	//constructor protected, para no poder hacer new component,
	//pero para que las hijas puedan llamar correctamente al constructor y destructor

	//ambos vacios, no crean ni destruyen nada
	Component() {
		
		//indicamos que el ultimo componente creado es this
		UID_Manager::setLastComponentCreated(this);
	};

	//destructor virtual para evitar fugas de memoria
	virtual ~Component() {};

	//constructor por copia
	Component(const Component& other) 
		:
		_gameObject(nullptr),//se debera asignar desde fuera
		_enabled(other._enabled),
		_alive(other._alive),
		_myType(other._myType)

	{
		//indicamos que el ultimo componente creado es this
		UID_Manager::setLastComponentCreated(this);

		//limpiar la lista de referencias, para que la lista tenga solo las nuevas referencias
		_references.clear();
	
	}

	
private:

	//puntero a la entidad a la que pertenece el componente
	GameObject* _gameObject = nullptr;

	//por defecto a habilitado
	bool _enabled = true;

	//para indicar si el componente va a ser destruido (si _alive es false, no se permite llamar a onEnable/onDisable)
	bool _alive = true;

	//por defecto update, pero se debe asignar desde fuera al crear el componente
	CompType _myType = CompType::UPDATE;


	//lista de referencias en este script
	//son punteros para modificar las mismas variables que use el programador
	std::vector<ReferenceVDK_Object*> _references;


public:

	//para que scene pueda acceder a atributos de la clase
	friend Scene;

};



}


#endif // !COMPONENT_H
