#pragma once

#include <stdexcept>

namespace vdk_Utils
{

class VdkException : public std::runtime_error
{
    VdkException(const char *what_arg);
    virtual ~VdkException();
};

} // namespace vdk_Utils