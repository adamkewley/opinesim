#include "DelimFileAdapter.h"

#include <ranges>
#include <regex>

namespace
{
    const std::regex& endheaderMatcher()
    {
        static const std::regex matcher{R"([ \t]*)" + std::string{OpenSim::detail::_endHeaderString} + R"([ \t]*)"};
        return matcher;
    }
    const std::regex& keyValueMatcher()
    {
        static const std::regex matcher{R"((.*)=(.*))"};
        return matcher;
    }
}

bool OpenSim::detail::matchesEndHeader(const std::string& line)
{
    return std::regex_match(line, endheaderMatcher());
}

bool OpenSim::detail::matchesDataLine(const std::string& line, const std::string& delims)
{
    if (line.size() < 2) {
        return false;  // Too short
    }
    if (not ('0' <= line[0] and line[0] <= '9')) {
        return false;  // Doesn't begin with a number
    }

    return ('0' <= line[1] and line[1] <= '9')
        or (line[1] == '.')
        or (line[1] == ' ')
        or (line[1] == '-')
        or (delims.find(line[1]) != std::string::npos);
}

std::optional<std::pair<std::string, std::string>> OpenSim::detail::tryMatchKeyValue(const std::string& line)
{
    std::smatch matchRes{};
    if (std::regex_match(line, matchRes, keyValueMatcher())) {
        return std::pair{matchRes[1].str(), matchRes[2].str()};
    } else {
        return std::nullopt;
    }
}
