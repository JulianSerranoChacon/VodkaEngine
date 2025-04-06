#include "ScriptingMain.h"

#include <iostream>
#include "lua.hpp"
#include "LuaBridge.h"

namespace vdk_scripting {

    /*
	int sayHello(lua_State* L) {
		std::cout << "Hola desde C++!" << std::endl;
		return 0; // Retornamos 0 porque no devolvemos valores a Lua
	}
    */

	void helloScripting() {

		//std::cout << "Hello from scripting module !!!" << '\n';

        /*
         // Inicializar Lua
        lua_State* L = luaL_newstate();
        luaL_openlibs(L); // Cargar bibliotecas estándar de Lua

        // Registrar la función en Lua usando LuaBridge
        luabridge::getGlobalNamespace(L)
            .addFunction("sayHello", sayHello);

        // Script en Lua
        const char* luaScript =
            "sayHello()"; // Llama a la función C++

        // Ejecutar script Lua
        if (luaL_dostring(L, luaScript)) {
            std::cerr << "Error ejecutando Lua: " << lua_tostring(L, -1) << std::endl;
        }

        // Cerrar Lua
        lua_close(L);
        */
	}

}
