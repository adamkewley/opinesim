#include "TableProcessor.h"

#include <format>

void OpenSim::TabOpLowPassFilter::operate(TimeSeriesTable& table, const Model* model) const
{
    if (get_cutoff_frequency() != -1) {
        OPENSIM_THROW_IF(
            get_cutoff_frequency() <= 0,
            Exception,
            std::format("Expected cutoff frequency to be positive, but got {}.", get_cutoff_frequency())
        );

        const auto& times = table.getIndependentColumn();
        double initialTime = times.front();
        double finalTime = times.back();
        TableUtilities::filterLowpass(
            table, get_cutoff_frequency(), true);
        if (get_trim_to_original_time_range()) {
            table.trim(initialTime, finalTime);
        }
    }
}
