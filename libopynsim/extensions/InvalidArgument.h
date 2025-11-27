#pragma once

#include <OpenSim/Common/Exception.h>

#include <string>

namespace OpenSim
{
    class InvalidArgument : public Exception {
    public:
        InvalidArgument(
            const std::string& file,
            size_t line,
            const std::string& func,
            const std::string& msg = ""
        );
    };
}
