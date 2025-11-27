#pragma once

#include <OpenSim/Common/Exception.h>

namespace OpenSim
{
    class NonUniqueLabels : public OpenSim::Exception {
    public:
        using Exception::Exception;
    };
}
