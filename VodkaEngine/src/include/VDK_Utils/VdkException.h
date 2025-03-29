#pragma once

#include <stdexcept>

namespace vdk_Utils
{

class VdkException : public std::runtime_error
{
    VdkException(const char *what_arg);
};

class BadLuaFormat : VdkException
{
    BadLuaFormat(const char *what_arg);
};

class FatalVdkError : VdkException
{
    FatalVdkError(const char *what_arg);
};

} // namespace vdk_Utils