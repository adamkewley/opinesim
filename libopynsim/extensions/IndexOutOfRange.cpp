#include "IndexOutOfRange.h"

OpenSim::IndexOutOfRange::IndexOutOfRange(
    const std::string& file,
    size_t line,
    const std::string& func,
    size_t index,
    size_t min,
    size_t max) :

    Exception(file, line, func)
{
    std::string msg = "min = " + std::to_string(min);
    msg += " max = " + std::to_string(max);
    msg += " index = " + std::to_string(index);

    addMessage(msg);
}
