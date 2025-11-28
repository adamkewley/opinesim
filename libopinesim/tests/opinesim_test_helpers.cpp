#include "opinesim_test_helpers.h"

#include <algorithm>
#include <cmath>
#include <string_view>

namespace
{
    // Performs equivalent check of std::fabs(lhs - rhs) <= margin
    // But without the subtraction to allow for INFINITY in comparison
    bool is_within_margin(double lhs, double rhs, double margin)
    {
        return (lhs + margin >= rhs) and (rhs + margin >= lhs);
    }
}

bool opine::contains(std::string_view sv, std::string_view substr)
{
    return std::search(sv.begin(), sv.end(), substr.begin(), substr.end()) != sv.end();
}

bool opine::catch2_approx_equals(double lhs, double rhs, double eps)
{
    // from: https://github.com/catchorg/Catch2/blob/v3.3.0/src/catch2/catch_approx.cpp#L54
    if (is_within_margin(lhs, rhs, 0.0)) {
        return true;
    }

    const double scaled_margin = eps * std::fabs(std::isinf(lhs) ? 0 : lhs);
    return is_within_margin(lhs, rhs, scaled_margin);
}
