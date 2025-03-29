#include "VdkException.h"


vdk_Utils::VdkException::VdkException(const char *what_arg) : std::runtime_error(what_arg)
{
}


