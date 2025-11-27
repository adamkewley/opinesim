#include "InvalidCall.h"

OpenSim::InvalidCall::InvalidCall(
    const std::string& file,
    size_t line,
    const std::string& func,
    const std::string& msg) :

    Exception(file, line, func)
{
    std::string mesg = "Invalid Call. " + msg;
    addMessage(mesg);
}
