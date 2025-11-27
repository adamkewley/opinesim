/* -------------------------------------------------------------------------- *
 *                           OpenSim:  Logger.h                               *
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

#pragma once

#include <libopinesim/opinesimconfig.h>

#include <atomic>
#include <format>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace OpenSim
{
    class LogSink;

    /// This is a singleton class (single instance) for logging messages and
    /// controlling how those messages are presented to the user.
    class OPINESIM_API Logger {
    public:
        ///  This is a static singleton class: there is no way of constructing it
        Logger() = delete;

        /// This enum lists the types of messages that should be logged. These
        /// levels match those of the spdlog logging library that OpenSim uses for
        /// logging.
        enum class Level {
            /// Do not log any messages. Useful when running an optimization or
            /// automated pipeline.
            Off = 6,
            /// Only log critical errors.
            Critical = 5,
            /// Log all messages that require user intervention.
            Error = 4,
            /// Log warnings. Warnings are generated when the software will proceed
            /// but the user should check their input.
            Warn = 3,
            /// Default.
            Info = 2,
            /// Log information that may be useful when debugging the operation of
            /// the
            /// software to investigate unexpected results.
            Debug = 1,
            /// Log as much as possible, including messages that describe the
            /// software's
            /// behavior step by step. Note: OpenSim has very few Trace-level
            /// messages.
            Trace = 0
        };

        /// Log messages of importance `level` and greater.
        /// For example, if the level is set to Info, then Critical, Error, Warn,
        /// and Info messages are logged, while Debug and Trace messages are not
        /// logged.
        static void setLevel(Level level) { g_LogLevel = level; }
        static Level getLevel() { return g_LogLevel.load(); }

        /// Returns true if messages at the provided level should be logged,
        /// based on the set logging level. The following code will produce output:
        /// @code
        /// Log::setLevel(Log::Level::Warn);
        /// if (shouldLog(Log::Level::Error)) {
        ///     std::cout << "Error encountered." << std::endl;
        /// }
        /// @endcode
        static bool shouldLog(Level level) { return level >= g_LogLevel; }

        template<typename... Args>
        static void log_message(Level level, std::format_string<Args...> fmt, Args&&... args)
        {
            if (not shouldLog(level)) {
                return;
            }
            sinkMessage(level,  std::format(fmt, std::forward<Args>(args)...));
        }

        /// Use this function to log messages that would normally be sent to
        /// std::cout. These messages always appear, and are also logged to the
        /// filesink (addFileSink()) and any sinks added via addSink().
        /// The main use case for this function is inside of functions whose intent
        /// is to print information (e.g., Component::printSubcomponentInfo()).
        /// Besides such use cases, this function should be used sparingly to
        /// give users control over what gets logged.
        template <typename... Args>
        static void cout(std::format_string<Args...> fmt, Args&&... args)
        {
            coutSinkMessage(std::nullopt, std::format(fmt, std::forward<Args>(args)...));
        }

        /// @}

        /// Remove the filesink if it exists.
        /// If the filesink was already removed, then this does nothing.
        /// @note This function is not thread-safe. Do not invoke this function
        /// concurrently, or concurrently with addSink() or removeSink().
        static void removeFileSink()
        {
            // deprecated: this is just here for OpenSim Creator compatibility
        }

        /// Start reporting messages to the provided sink.
        /// @note This function is not thread-safe. Do not invoke this function
        /// concurrently, or concurrently with addLogFile() or removeSink().
        static void addSink(const std::shared_ptr<LogSink>& sink);

        /// Remove a sink. If it doesn't exist, do nothing.
        /// @note This function is not thread-safe. Do not invoke this function
        /// concurrently, or concurrently with addLogFile() or addSink().
        static void removeSink(const std::shared_ptr<LogSink>& sink);

    private:
        static constinit std::atomic<Level> g_LogLevel;
        static void sinkMessage(std::optional<Level>, const std::string&);
        static void coutSinkMessage(std::optional<Level>, const std::string&);
    };

    template<typename... Args>
    void log_critical(std::format_string<Args...> fmt, Args&&... args)
    {
        Logger::log_message(Logger::Level::Critical, fmt, std::forward<Args>(args)...);
    }

    void log_critical(std::string_view message);

    template<typename... Args>
    void log_error(std::format_string<Args...> fmt, Args&&... args)
    {
        Logger::log_message(Logger::Level::Error, fmt, std::forward<Args>(args)...);
    }

    void log_error(std::string_view message);

    template<typename... Args>
    void log_warn(std::format_string<Args...> fmt, Args&&... args)
    {
        Logger::log_message(Logger::Level::Warn, fmt, std::forward<Args>(args)...);
    }

    void log_warn(std::string_view message);

    template<typename... Args>
    void log_info(std::format_string<Args...> fmt, Args&&... args)
    {
        Logger::log_message(Logger::Level::Info, fmt, std::forward<Args>(args)...);
    }

    void log_info(std::string_view message);

    template<typename... Args>
    void log_debug(std::format_string<Args...> fmt, Args&&... args)
    {
        Logger::log_message(Logger::Level::Debug, fmt, std::forward<Args>(args)...);
    }

    void log_debug(std::string_view message);

    template<typename... Args>
    void log_trace(std::format_string<Args...> fmt, Args&&... args)
    {
        Logger::log_message(Logger::Level::Trace, fmt, std::forward<Args>(args)...);
    }

    void log_trace(std::string_view message);

    template<typename... Args>
    void log_cout(std::format_string<Args...> fmt, Args&&... args)
    {
        Logger::cout(fmt, std::forward<Args>(args)...);
    }

    void log_cout(std::string_view message);
}
