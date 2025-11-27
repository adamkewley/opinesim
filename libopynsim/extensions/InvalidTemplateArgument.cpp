#include "InvalidTemplateArgument.h"

OpenSim::InvalidTemplateArgument::InvalidTemplateArgument(
    const std::string& file,
    size_t line,
    const std::string& func,
    const std::string& msg) :

    Exception(file, line, func)
{
    std::string mesg = "Invalid Template argument. " + msg;
    addMessage(mesg);
}
