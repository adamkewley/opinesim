#pragma once

#include <OpenSim/Common/Exception.h>

#include <cstddef>
#include <string>

namespace OpenSim
{
    class InvalidCall : public Exception {
    public:
        InvalidCall(
            const std::string& file,
            size_t line,
            const std::string& func,
            const std::string& msg = ""
        );
    };
}
