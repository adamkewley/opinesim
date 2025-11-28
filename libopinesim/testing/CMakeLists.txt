option(OPYN_DISCOVER_TESTS "Automatically run test discovery (IDE integration)" ON)

include(GoogleTest)
find_package(GTest REQUIRED CONFIG)
find_package(Catch2 REQUIRED CONFIG)

# Generate `testopinesimconfig.h`
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/testopinesimconfig.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/generated/libopinesim/testing/testopinesimconfig.h"
)

# Copy test resources into the build directory
if(TRUE)
    file(GLOB_RECURSE OPYN_OPENSIM_TEST_RESOURCES LIST_DIRECTORIES FALSE RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} resources/*)
    list(FILTER OPYN_OPENSIM_TEST_RESOURCES EXCLUDE REGEX ".gitattributes")         # edge-case: not used by the test suite
    list(FILTER OPYN_OPENSIM_TEST_RESOURCES EXCLUDE REGEX "ExternalLoadsInSubdir")  # edge-case: this test cares about the directory structure...
    list(APPEND OPYN_OPENSIM_TEST_RESOURCES "resources/ExternalLoadsInSubdir")      #            ... so explicitly copy the whole directory
    foreach(OPYN_OPENSIM_TEST_RESOURCE ${OPYN_OPENSIM_TEST_RESOURCES})
        file(COPY ${OPYN_OPENSIM_TEST_RESOURCE} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
    endforeach()
    unset(OPYN_OPENSIM_TEST_RESOURCES)
endif()

# Glob for all non-test `.cpp` files that may be used by the tests
file(GLOB_RECURSE OPYN_TEST_HELPER_SOURCES *.cpp)
list(FILTER OPYN_TEST_HELPER_SOURCES EXCLUDE REGEX "tests.cpp$")

# Build all googletest tests (`*.tests.cpp`) as `testopinesim`
if(TRUE)
    # Glob for all googletest files, which are always named `*.tests.cpp`
    file(GLOB_RECURSE OPYN_GOOGLETEST_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/../*.tests.cpp")

    add_executable(testopinesim ${OPYN_GOOGLETEST_SOURCES} ${OPYN_TEST_HELPER_SOURCES})
    set_target_properties(testopinesim PROPERTIES CXX_EXTENSIONS OFF)
    target_compile_features(testopinesim PUBLIC cxx_std_20)
    target_include_directories(testopinesim PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}/generated"  # so that `#include <libopinesim/testing/testopinesimconfig.h>` works
    )
    target_link_libraries(testopinesim PRIVATE opinesim GTest::gtest GTest::gtest_main)

    # If requested, tell CMake (+IDEs) how to discover all googletests
    if(OPYN_DISCOVER_TESTS)
        gtest_discover_tests(testopinesim DISCOVERY_TIMEOUT 30)
    endif()

    unset(OPYN_GOOGLETEST_SOURCES)
endif()

# Build all legacy OpenSim Catch2 tests (`*.c2tests.cpp`) as `testopinesim_catch2`
if(TRUE)
    # Glob for all Catch2 test files, which are always named `*.c2tests.cpp`
    file(GLOB_RECURSE OPYN_CATCH2TEST_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/../*.c2tests.cpp")

    add_executable(testopinesim_catch2 ${OPYN_CATCH2TEST_SOURCES} ${OPYN_TEST_HELPER_SOURCES})
    set_target_properties(testopinesim_catch2 PROPERTIES CXX_EXTENSIONS OFF)
    target_compile_features(testopinesim_catch2 PUBLIC cxx_std_20)
    target_include_directories(testopinesim_catch2 PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}/generated"  # so that `#include <libopinesim/testing/testopinesimconfig.h>` works
    )
    target_link_libraries(testopinesim_catch2 PRIVATE opinesim Catch2::Catch2WithMain)

    # If requested, tell CMake (+IDEs) how to discover all Catch2 tests
    if(OPYN_DISCOVER_TESTS)
        include(Catch)
        catch_discover_tests(testopinesim_catch2)
    endif()

    unset(OPYN_CATCH2TEST_SOURCES)
endif()
