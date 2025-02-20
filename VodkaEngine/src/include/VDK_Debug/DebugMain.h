#pragma once

#pragma once

#ifndef DEBUG_MAIN_H
#define DEBUG_MAIN_H

#include <format>
#include <source_location>
#include <string>

// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

namespace vdk_debug
{

VDK_API void helloDebug();

std::string consColor(int id)
{
    return std::format("\033[{}m",id);
}

void log(const std::string& msg,const std::source_location &location = std::source_location::current())
{
}


void warning();

void error();

} // namespace vdk_debug

#endif
