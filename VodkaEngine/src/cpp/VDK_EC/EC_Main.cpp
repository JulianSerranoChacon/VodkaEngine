#include "EC_Main.h"

#include <iostream>


#include <typeinfo>


namespace vdk_EC {


	


	template <typename Derived>
	class A {
	public:
		A() {
			std::cout << "Real type: " << typeid(Derived).name() << std::endl;
		}
	};

	class B : public A<B> {
	public:
		B() : A() {}
	};


	class Component;

	Component* createComponent(std::string name);


	class Factory {

		//std::map<std::string,Component> 

		


	};


	void helloEC() {

		//A a;
		B b;

		std::cout << "Hello from EC module !!!" << '\n';
	}

}
