#pragma once

#include <stdexcept>
#include "checkML.h"

namespace vdk_Utils
{

class VdkException : public std::runtime_error
{
public:
    VdkException(const char *what_arg);
};

class BadLuaFormat : VdkException
{
public:
    BadLuaFormat(const char *what_arg);
};

class FatalVdkError : VdkException
{
public:
    FatalVdkError(const char *what_arg);
};

} // namespace vdk_Utils