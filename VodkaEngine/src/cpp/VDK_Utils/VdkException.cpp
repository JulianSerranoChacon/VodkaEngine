#include "VdkException.h"


namespace vdk_Utils
{

VdkException::VdkException(const char *what_arg, const std::source_location &location)
    : std::runtime_error(what_arg)
{
    _file = location.file_name();
    _line = location.line();
}

std::string VdkException::file()
{
    return _file;
}

int VdkException::line()
{
    return _line;
}

// Metodos para clases de error mas especificas

BadLuaFormat::BadLuaFormat(const char *what_arg, const std::source_location &location)
    : VdkException(what_arg)
{
}

FatalVdkError::FatalVdkError(const char *what_arg, const std::source_location &location)
    : VdkException(what_arg)
{
}

} // namespace vdk_Utils
