#pragma once

#include <OpenSim/Common/Reporter.h>
#include <OpenSim/Common/Logger.h>

#include <format>

namespace OpenSim
{
    /** A reporter that simply prints quantities to the console
    (command window or terminal), perhaps to monitor the progress of a simulation
    as it executes.
    @ingroup reporters
    */
    template <typename T>
    class ConsoleReporter_ : public Reporter<T> {
        OpenSim_DECLARE_CONCRETE_OBJECT_T(ConsoleReporter_, T, Reporter<T>);

        // TODO num significant digits (override).
    public:
        ConsoleReporter_() = default;
        virtual ~ConsoleReporter_() = default;

    private:
        void implementReport(const SimTK::State& state) const override {
            // Output::getNumberOfSignificantDigits().
            const auto& input = this->template getInput<T>("inputs");

            if (state.getTime() <= SimTK::Eps) {
                // reset print count if we reset the simulation
                const_cast<ConsoleReporter_<T>*>(this)->_printCount = 0;
            }

            // Find the length of the longest label.
            int lengthOfLongestLabel = 0;
            for (auto idx = 0u; idx < input.getNumConnectees(); ++idx) {
                lengthOfLongestLabel = std::max(
                    lengthOfLongestLabel,
                    (int)input.getLabel(idx).size());
            }

            // Periodically display column headers.
            if (_printCount % 40 == 0) {
                log_cout("[{}]", this->getName());

                // Split labels over multiple lines.
                // Round up to the nearest multiple of _width to determine the
                // number of header rows.
                const int numHeaderRows = (lengthOfLongestLabel -1) / _width + 1;

                // Display labels in chunks of size _width.
                for (int row = 0; row < numHeaderRows; ++row)
                {
                    std::string msg;

                    // Time column.
                    if (row == numHeaderRows-1)
                        msg += std::format("{:>{}}| ", "time", _width);
                    else
                        msg += std::format("{:>{}}| ", "", _width);

                    // Data columns.
                    for (auto idx = 0u; idx < input.getNumConnectees(); ++idx) {
                        const auto& outName = input.getLabel(idx);
                        const std::string lbl =
                            std::string(numHeaderRows*_width - outName.size(), ' ')
                            + outName;
                        msg += std::format("{}| ", lbl.substr(_width*row, _width));
                    }
                    log_cout(msg);
                }

                // Horizontal rule.
                std::string msg;
                for (auto idx = 0u; idx <= input.getNumConnectees(); ++idx)
                    msg += std::string(_width, '-') + "| ";
                log_cout(msg);
            }

            // TODO set width based on number of significant digits.
            std::string msg;
            msg += std::format("{:>{}}| ", state.getTime(), _width);
            for (const auto& chan : input.getChannels()) {
                const auto& value = chan->getValue(state);
                const auto& nSigFigs = chan->getOutput().getNumberOfSignificantDigits();
                // Print `value` right-justified in a column with width `_width`,
                // using `nSigFigs`: {:>{_width}.{nSigFigs}g}
                msg += std::format("{:>{}.{}g}| ", value, _width, nSigFigs);
            }
            log_cout(msg);

            const_cast<ConsoleReporter_<T>*>(this)->_printCount++;
        }

        unsigned int _printCount = 0;
        int _width = 14;
    };

    /** @name Commonly used concrete ConsoleReporters */
    /// @{
    /** This table can report doubles; you can use this reporter to report muscle
    activation, a coordinate value, etc.
    @relates ConsoleReporter_
    @ingroup reporters
    */
    typedef ConsoleReporter_<SimTK::Real> ConsoleReporter;
    /** This table can report SimTK::Vec3%s, and thus can be used for reporting
    positions, velocities, accelerations, etc.
    @relates ConsoleReporter_
    @ingroup reporters
    */
    typedef ConsoleReporter_<SimTK::Vec3> ConsoleReporterVec3;
    /// @}
}
