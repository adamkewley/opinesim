#pragma once

#include <OpenSim/Common/Exception.h>

#include <cstddef>
#include <string>

namespace OpenSim
{
    class ComponentNotFound : public Exception {
    public:
        using Exception::Exception;

        ComponentNotFound(
            const std::string& file,
            size_t line,
            const std::string& func,
            const std::string& toFindName,
            const std::string& toFindClassName,
            const std::string& thisName
        );
    };
}
