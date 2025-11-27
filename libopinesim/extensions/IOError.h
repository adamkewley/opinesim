#pragma once

#include <OpenSim/Common/Exception.h>

namespace OpenSim
{
    class IOError : public Exception {
    public:
        using Exception::Exception;
    };
}
