cmake_minimum_required(VERSION 3.15)

project(opinesim VERSION 0.0.1 LANGUAGES CXX C)

option(BUILD_TESTING              "Build test suites"                 ON)

if (BUILD_TESTING)
    # This has to be done at the top-level, so that `ctest --show-only` works for
    # all test suites. It is how IDEs typically detect tests.
    #
    # `include(CTest)` isn't used because we don't want extra targets (e.g. `Continuous`).
    enable_testing()
endif()

add_subdirectory(libopinesim SYSTEM)
