#pragma once

#ifndef DEBUG_MAIN_H
#define DEBUG_MAIN_H

#include <format>
#include <iostream>
#include <source_location>
#include <string>
#pragma message("Debug")
// Macros para importar/exportar funciones, muy importante usarlas en las funciones/clases que
// queramos exportar

#ifdef EXPORTING_LIB // Si estamos compilando la DLL (vamos a exportar sus funciones)
#define VDK_API __declspec(dllexport) // Exporta las funciones
#else                                 // Si estamos usando la DLL (vamos a importar sus funciones)
#define VDK_API __declspec(dllimport) // Importa las funciones
#endif

namespace vdk_debug
{


inline std::string consColor(int id)
{
    return std::format("\033[{}m", id);
}

inline void log(const std::string &msg,
         const std::source_location &location = std::source_location::current())
{
#ifdef _DEBUG
    std::cout << consColor(94) << "[LOG]" << location.file_name() << " line(" << location.line()
              << "): \n"
              << consColor(0) << msg << "\n";
#endif // _DEBUG
}
 
inline std::source_location getLoc(const std::source_location& location = std::source_location::current()){

    return location;

}

template <typename... Args>
inline void testLog(const std::source_location& location,
        std::format_string<Args...> format_msg, Args&&... args) {

#ifdef _DEBUG
    std::string msg = std::format(format_msg, std::forward<Args>(args)...);

    std::cout << consColor(94) << "[TEST LOG]" << location.file_name() << " line(" << location.line()
        << "): \n"
        << consColor(0) << msg << "\n";
#endif // _DEBUG
}

inline void warning(const std::string &msg,
             const std::source_location &location = std::source_location::current())
{
#ifdef _DEBUG
    std::cout << consColor(93) << "[WARNING]" << location.file_name() << " line(" << location.line()
              << "): " << consColor(0) << msg << "\n";
#endif // _DEBUG
}

inline void error(const std::string &msg,
           const std::source_location &location = std::source_location::current())
{
    std::string waluigi = std::format("Hello    {}", "world");

    std::cout << consColor(91) << "[ERROR]"<<location.file_name() <<" (" << location.line() << "): " << consColor(0)
              << msg << "\n";
}


} // namespace vdk_debug

#endif
