#include "KeyNotFound.h"

OpenSim::KeyNotFound::KeyNotFound(
    const std::string& file,
    size_t line,
    const std::string& func,
    const std::string& key) :

    Exception(file, line, func)
{
    std::string msg = "Key '" + key + "' not found.";
    addMessage(msg);
}
