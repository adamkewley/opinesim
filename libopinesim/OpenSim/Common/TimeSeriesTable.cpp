#include "TimeSeriesTable.h"

#include <OpenSim/Common/Logger.h>

void OpenSim::detail::warnTrimmingResultedInEmptyTable()
{
    log_warn("Trimming resulted in an empty table.");
}
