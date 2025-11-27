#pragma once

#include <OpenSim/Common/Exception.h>

#include <cstddef>
#include <string>

namespace OpenSim
{
    class IndexOutOfRange : public Exception {
    public:
        IndexOutOfRange(
            const std::string& file,
            size_t line,
            const std::string& func,
            size_t index,
            size_t min,
            size_t max
        );
    };
}
