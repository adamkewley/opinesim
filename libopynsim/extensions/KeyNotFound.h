#pragma once

#include <OpenSim/Common/Exception.h>

#include <string>
#include <cstddef>

namespace OpenSim
{
    class KeyNotFound : public Exception {
    public:
        KeyNotFound(
            const std::string& file,
            size_t line,
            const std::string& func,
            const std::string& key
        );
    };
}
