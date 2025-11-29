#pragma once

#include <gtest/gtest.h>

#include <cmath>
#include <exception>
#include <limits>
#include <string>
#include <string_view>

namespace opine
{
    // returns true if `sv` contains `substr`
    bool contains(std::string_view sv, std::string_view substr);

    bool catch2_approx_equals(double lhs, double rhs, double eps = 100.0f*std::numeric_limits<float>::epsilon());
}

// this macro mostly exists for cross-compatibility with Catch2's `REQUIRE_THROWS_WITH`
#define OPINESIM_THROWS_WITH_SUBSTR(statement, substr)                          \
  GTEST_AMBIGUOUS_ELSE_BLOCKER_                                             \
  if (::testing::internal::TrueWithString gtest_msg{}) {                    \
    bool gtest_caught_expected = false;                                     \
    try {                                                                   \
      GTEST_SUPPRESS_UNREACHABLE_CODE_WARNING_BELOW_(statement);            \
    } catch (std::exception const& ex) {                                    \
      if (::opine::contains(ex.what(), substr)) {                            \
          gtest_caught_expected = true;                                     \
      }                                                                     \
      else {                                                                \
          std::string GTEST_CONCAT_TOKEN_(msg, __LINE__);                   \
          GTEST_CONCAT_TOKEN_(msg, __LINE__) += "Expected: " #statement                                    \
                            " throws an exception containing '" substr "'"  \
                            ".\n Actual: throws an exception with message: ";\
          GTEST_CONCAT_TOKEN_(msg, __LINE__) += ex.what();                                                 \
          gtest_msg.value = GTEST_CONCAT_TOKEN_(msg, __LINE__);             \
          goto GTEST_CONCAT_TOKEN_(gtest_label_testthrow_, __LINE__);       \
      }                                                                     \
    }                                                                       \
    catch (...) {                                                           \
      gtest_msg.value = "Expected: " #statement                             \
                        " throws an exception of type std::exception"       \
                        ".\n  Actual: it throws a different type.";         \
      goto GTEST_CONCAT_TOKEN_(gtest_label_testthrow_, __LINE__);           \
    }                                                                       \
    if (!gtest_caught_expected) {                                           \
      gtest_msg.value = "Expected: " #statement                             \
                        " throws a std::exception containing '" substr "'"  \
                        ".\n  Actual: it throws nothing.";                  \
      goto GTEST_CONCAT_TOKEN_(gtest_label_testthrow_, __LINE__);           \
    }                                                                       \
  } else /*NOLINT*/                                                         \
    GTEST_CONCAT_TOKEN_(gtest_label_testthrow_, __LINE__)                   \
        : GTEST_FATAL_FAILURE_(gtest_msg.value.c_str())

// stand-in for `CHECK(x == Approx(y))`
#define OPINESIM_CATCH2_APPROX(lhs, rhs)                                    \
    ASSERT_NEAR(lhs, rhs, 100.0f*std::numeric_limits<float>::epsilon() * std::fabs(std::isinf(lhs) ? 0 : lhs))
