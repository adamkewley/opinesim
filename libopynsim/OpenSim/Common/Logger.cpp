/* -------------------------------------------------------------------------- *
 *                           OpenSim:  Logger.cpp                             *
 * -------------------------------------------------------------------------- *
 * The OpenSim API is a toolkit for musculoskeletal modeling and simulation.  *
 * See http://opensim.stanford.edu and the NOTICE file for more information.  *
 * OpenSim is developed at Stanford University and supported by the US        *
 * National Institutes of Health (U54 GM072970, R24 HD065690) and by DARPA    *
 * through the Warrior Web program.                                           *
 *                                                                            *
 * Copyright (c) 2005-2019 Stanford University and the Authors                *
 *                                                                            *
 * Licensed under the Apache License, Version 2.0 (the "License"); you may    *
 * not use this file except in compliance with the License. You may obtain a  *
 * copy of the License at http://www.apache.org/licenses/LICENSE-2.0.         *
 *                                                                            *
 * Unless required by applicable law or agreed to in writing, software        *
 * distributed under the License is distributed on an "AS IS" BASIS,          *
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.   *
 * See the License for the specific language governing permissions and        *
 * limitations under the License.                                             *
 * -------------------------------------------------------------------------- */

#include "Logger.h"

#include <OpenSim/Common/LogSink.h>

#include <atomic>
#include <iostream>
#include <memory>
#include <mutex>
#include <string_view>
#include <string>
#include <vector>

using namespace OpenSim;

namespace
{
    // Storage for caller-customized `LogSink`s
    class MutexGuardedLogSinks final {
    public:
        void addSink(const std::shared_ptr<LogSink>& sink)
        {
            const std::lock_guard guard{m_Mutex};
            m_Sinks.push_back(sink);
        }

        void removeSink(const std::shared_ptr<LogSink>& sink)
        {
            const std::lock_guard guard{m_Mutex};
            std::erase(m_Sinks, sink);
        }

        void sinkMessage(const std::string& message)
        {
            const std::lock_guard guard{m_Mutex};
            for (auto& sink : m_Sinks)
            {
                sink->sink(message);
            }
        }
    private:
        std::mutex m_Mutex;
        std::vector<std::shared_ptr<LogSink>> m_Sinks;
    };

    std::string_view to_string(OpenSim::Logger::Level level)
    {
        switch (level) {
        case OpenSim::Logger::Level::Off:      return "Off";
        case OpenSim::Logger::Level::Critical: return "Critical";
        case OpenSim::Logger::Level::Error:    return "Error";
        case OpenSim::Logger::Level::Warn:     return "Warn";
        case OpenSim::Logger::Level::Info:     return "Info";
        case OpenSim::Logger::Level::Debug:    return "Debug";
        case OpenSim::Logger::Level::Trace:    return "Trace";
        default:                               return "Unknown";
        };
    }
}

constinit std::atomic<OpenSim::Logger::Level> OpenSim::Logger::g_LogLevel = OpenSim::Logger::Level::Info;
MutexGuardedLogSinks g_Sinks;

void OpenSim::Logger::addSink(const std::shared_ptr<LogSink>& sink) { g_Sinks.addSink(sink); }
void OpenSim::Logger::removeSink(const std::shared_ptr<LogSink>& sink) { g_Sinks.removeSink(sink); }
void OpenSim::Logger::sinkMessage(std::optional<Level> level, const std::string& message)
{
    g_Sinks.sinkMessage(message);
}
void OpenSim::Logger::coutSinkMessage(std::optional<Level> level, const std::string& message)
{
    std::cout << message << std::endl;
    sinkMessage(std::nullopt, message);
}

void OpenSim::log_critical(std::string_view message)
{
    Logger::log_message(Logger::Level::Critical, "{}", message);
}

void OpenSim::log_error(std::string_view message)
{
    Logger::log_message(Logger::Level::Error, "{}", message);
}

void OpenSim::log_warn(std::string_view message)
{
    Logger::log_message(Logger::Level::Warn, "{}", message);
}

void OpenSim::log_info(std::string_view message)
{
    Logger::log_message(Logger::Level::Info, "{}", message);
}

void OpenSim::log_debug(std::string_view message)
{
    Logger::log_message(Logger::Level::Debug, "{}", message);
}

void OpenSim::log_trace(std::string_view message)
{
    Logger::log_message(Logger::Level::Trace, "{}", message);
}

void OpenSim::log_cout(std::string_view message)
{
    Logger::cout("{}", message);
}
