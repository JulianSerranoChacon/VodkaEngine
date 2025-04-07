#include "VdkException.h"


vdk_Utils::VdkException::VdkException(const char *what_arg) : std::runtime_error(what_arg)
{
}

vdk_Utils::BadLuaFormat::BadLuaFormat(const char *what_arg) : VdkException(what_arg)
{
}

vdk_Utils::FatalVdkError::FatalVdkError(const char *what_arg) : VdkException(what_arg)
{
}
