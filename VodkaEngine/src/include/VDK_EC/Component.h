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

	/**
	* @brief Clase base de la que heredan las referencias a objetos VDK
	* 
	* Contiene un puntero al componente que es "propietario" de dicha referencia
	*/
	class ReferenceVDK_Object {

	public:

		//constructor default
		ReferenceVDK_Object() {};

		//constructor por copia, reseteamos el bool de control
		ReferenceVDK_Object(const ReferenceVDK_Object & other) {
			_registered = false;
		}

	protected:
		bool _registered = false;

		//metodo para registrar la referencia en el ultimo componente creado
		void registerReference(ReferenceVDK_Object* ref) {

			if (!_registered) {
				UID_Manager::getLastComponentCreated()->_references.push_back(ref);
				_registered = true;
			}
		}
	};
	


	/**
	* @brief Clase template wrapper de referencias a GameObjects o a Components
	* 
	* Contiene un puntero al tipo en concreto que se quiera referenciar y sobrecarga varios operadores 
	* para facilitar el uso de la clase
	*/
	template<typename T>
	class Reference : public ReferenceVDK_Object{

	private:

		//puntero al objeto en si
		T* _ptr = nullptr;

	public: 

		//garantizamos que el template solo se usa con tipos que hereden de VDK_Object
		static_assert(std::is_base_of_v<VDK_Object, T>, "T debe heredar de VDK_Object");


		Reference(T* ptr = nullptr) {


			//garantizamos que lastComponent no es nullptr
			if (UID_Manager::getLastComponentCreated() == nullptr) {

				//TODO: Manejar el error
				
				//no se puede usar static_assert ya que el valor no se conoce en tiempo de compilacion
				//static_assert(owner != nullptr,"Al crear una referencia usando owner, owner debe ser distinto de nullprt");
				
				return;
			}


			//asignar prt 
			_ptr = ptr;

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



		#pragma endregion


	};


	#pragma region add/remove/get/has component

	//TEMPLATES PARA COMPONENTES
	//Se declaran en el scene.h ya que ahi se gestiona las listas de componentes
	//se declaran inline ya que son bastante sencillos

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




	/** 
	* @brief se llama 1 sola vez al crear el componente, en el instante en el que se crea (despues de todas las asignaciones de referencias)
	*/
	virtual void awake() {};

	/**
	* @brief se llama 1 sola vez al crear el componente (despues de todos los awake)
	*/
	virtual void start() {};

	/**
	* @brief se llama todos los frames
	*/
	virtual void update() {};

	/**
	* @brief se llama todos los frames, (despues de todos los update)
	*/
	virtual void lateUpdate() {};
	
	/**
	* @brief se llama cada un intervalo fijo de tiempo FIXED_DELTA_TIME, al inicio del frame antes que update
	*/
	virtual void fixedUpdate() {};

	/**
	* @brief se llama cuando el componente pasa a la lista de componentes que se ejecutan (las veces que ocurra)
	* 
	* si el componente se crea activo, se llama despues de el start
	*/
	virtual void onEnable() {};

	
	/**
	* @brief se llama cuando el componente pasa a la lista de componentes que no se ejecutan (las veces que ocurra)
	* 
	* si el componente no se crea activo, NO se llama al inicio
	* se llama antes de onDestroy , cuando se destruye el objeto
	*/
	virtual void onDisable() {};

	/**
	* @brief se llama cuando se destruye el componente, puede ocurrir al usar remove component o cuando se destruye el objeto o escena a la que pertenecen
	* 
	* se llama despues de onDisable en la llamada a Destroy
	*/
	virtual void onDestroy() {};

	/**
	* @brief devuelve el gameObject que contiene este componente
	*/
	virtual GameObject* getGameObject() final { return _gameObject; }



	
	//se declara en el scene ya que se puede llamar a OnEnable/OnDisable
	/**
	* @brief cambia el estado de enabled del componente, puede llamar a onEnable/onDisable
	*/
	void setEnabled(bool b);
	
	/**
	* @brief consulta si el componente esta enabled
	*/
	virtual inline bool isEnabled() const final { return _enabled; }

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

	virtual ~Component() {};

	//constructor por copia
	Component(const Component& other) 
		:
		_gameObject(nullptr),//se debera asignar desde fuera
		_enabled(other._enabled)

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
