#pragma once

#include <OpenSim/Common/LogSink.h>

#include <string>

namespace OpenSim
{
    /// This sink stores all messages in a string. This is useful for testing the
    /// content of logs.
    class OPINESIM_API StringLogSink final : public LogSink {
    public:
        /// Clear the contents of the string.
        void clear() {
            m_messages.clear();
        }
        /// Obtain the string.
        const std::string& getString() const {
            return m_messages;
        }
    private:
        void sinkImpl(const std::string& msg) override {
            m_messages += msg + "\n";
        }
    private:
        std::string m_messages;
    };
}
