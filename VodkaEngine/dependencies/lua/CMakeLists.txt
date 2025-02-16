cmake_minimum_required(VERSION 3.20)  
project(lua C)  

set(CMAKE_C_STANDARD 99) # Lua usa C99


# Archivos fuente de Lua
file(GLOB_RECURSE SOURCES "src/*.c")

# Excluir archivos del intérprete y la shell interactiva (queremos solo la librería)
list(FILTER SOURCES EXCLUDE REGEX ".*lua.c") 
list(FILTER SOURCES EXCLUDE REGEX ".*luac.c")

# Crear la librería compartida (DLL)
add_library(lua SHARED ${SOURCES})


set(MAIN_SOLUTION_DIR "${CMAKE_SOURCE_DIR}/../..")

if(CMAKE_GENERATOR_PLATFORM STREQUAL "")
    message(FATAL_ERROR "Error: Debes especificar la arquitectura para compilar usando la opcion -A <Win32>/<x64>")
endif()


if(CMAKE_GENERATOR_PLATFORM STREQUAL "x64")
    set_target_properties(lua PROPERTIES
        OUTPUT_NAME "lua_x64_$<CONFIG>"
    )
elseif(CMAKE_GENERATOR_PLATFORM STREQUAL "Win32")
    set_target_properties(lua PROPERTIES
        OUTPUT_NAME "lua_Win32_$<CONFIG>"
    ) 
else() 
    set_target_properties(lua PROPERTIES
        OUTPUT_NAME "lua_unknow_$<CONFIG>"
    ) 
    
endif()

# Directorios específicos para Debug y Release
set_target_properties(lua PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${MAIN_SOLUTION_DIR}/build"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${MAIN_SOLUTION_DIR}/build"
    ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${MAIN_SOLUTION_DIR}/lib/${CMAKE_PROJECT_NAME}"
    ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${MAIN_SOLUTION_DIR}/lib/${CMAKE_PROJECT_NAME}"
)


# Incluir los headers en la compilación
target_include_directories(lua PRIVATE src)


# Definir exportaciones para Windows
if (WIN32)
    target_compile_definitions(lua PRIVATE LUA_BUILD_AS_DLL)
endif()


if(CMAKE_GENERATOR_PLATFORM STREQUAL "x64")
    message(STATUS "Compilando para 64-bit")
elseif(CMAKE_GENERATOR_PLATFORM STREQUAL "Win32")
    message(STATUS "Compilando para 32-bit")
endif()
