#include "VdkException.h"


namespace vdk_Utils
{

VdkException::VdkException(const char *what_arg, const std::source_location &location)
    : std::runtime_error(what_arg)
{
    _file = location.file_name();
    _line = location.line();
    _location = location;
}

VdkException::VdkException( VdkException& e ):std::runtime_error(e.what())
{
    _line = e._line;
    _file = e._file;
    _location = e._location;
}


// Metodos para clases de error mas especificas

BadLuaFormat::BadLuaFormat(const char *what_arg, const std::source_location &location)
    : VdkException(what_arg,location)
{
}

FatalVdkError::FatalVdkError(const char *what_arg, const std::source_location &location)
    : VdkException(what_arg,location)
{
}

} // namespace vdk_Utils
