#pragma once

#include <stdexcept>
#include <source_location>

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

namespace vdk_Utils
{

VDK_API class VdkException : public std::runtime_error
{
public:
    VdkException(const char *what_arg,
                 const std::source_location &location = std::source_location::current());
    VDK_API const std::source_location &locator();

private:
    const std::source_location mLocation;
};

VDK_API class BadLuaFormat : public VdkException
{
public:
    BadLuaFormat(const char *what_arg,
                 const std::source_location &location = std::source_location::current());
};

VDK_API class FatalVdkError : public VdkException
{
public:
    FatalVdkError(const char *what_arg,
                  const std::source_location &location = std::source_location::current());
};

} // namespace vdk_Utils