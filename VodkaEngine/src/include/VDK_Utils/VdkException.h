#pragma once

#include <stdexcept>
#include <source_location>
#include <string>

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

namespace vdk_Utils
{

/**
 * @brief Excepcion basica de Vodka Engine
 */
VDK_API class VdkException : public std::runtime_error
{
public:
    VdkException(const char *what_arg,
                 const std::source_location &location = std::source_location::current());

    VdkException( VdkException& e );
    VDK_API std::string file();
    VDK_API int line();
    const std::source_location& getLocation() {
        return _location;
    }
private:
    std::string _file;
    int _line;
    std::source_location _location;
};


/**
 * @brief Excepcion para lanzar errores en la carga de escenas o entidades mediante Lua
 */
VDK_API class BadLuaFormat : public VdkException
{
public:
    BadLuaFormat(const char *what_arg,
                 const std::source_location &location = std::source_location::current());
};


/**
 * @brief Excepcion para lanzar errores criticos que pueden terminar la ejecucion
 */
VDK_API class FatalVdkError : public VdkException
{
public:
    FatalVdkError(const char *what_arg,
                  const std::source_location &location = std::source_location::current());
};

} // namespace vdk_Utils