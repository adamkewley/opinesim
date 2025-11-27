#include "InvalidArgument.h"

OpenSim::InvalidArgument::InvalidArgument(
    const std::string& file,
    size_t line,
    const std::string& func,
    const std::string& msg) :

    Exception(file, line, func)
{
    std::string mesg = "Invalid Argument. " + msg;
    addMessage(mesg);
}
