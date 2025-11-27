cmake_minimum_required(VERSION 3.15)

project(opynsim VERSION 0.0.1 LANGUAGES CXX C)

option(BUILD_TESTING              "Build test suites"                 ON)
option(OPYN_BUILD_UI              "Build the OpenSim Creator UI"      ON)
option(OPYN_BUILD_PYTHON_BINDINGS "Build Python bindings for opynsim" ON)

if (BUILD_TESTING)
    # This has to be done at the top-level, so that `ctest --show-only` works for
    # all test suites. It is how IDEs typically detect tests.
    #
    # `include(CTest)` isn't used because we don't want extra targets (e.g. `Continuous`).
    enable_testing()
endif()

add_subdirectory(libopynsim SYSTEM)

if (OPYN_BUILD_UI)
    add_library(osim ALIAS libopynsim)  # OpenSim Creator depends on the `osim` library target (legacy)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/third_party/opensim-creator/liboscar)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/third_party/opensim-creator/libopensimcreator)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/third_party/opensim-creator/osc)
    set_target_properties(oscar PROPERTIES POSITION_INDEPENDENT_CODE ON)           # for `opynsim`
    set_target_properties(OpenSimCreator PROPERTIES POSITION_INDEPENDENT_CODE ON)  # for `opynsim`
endif()

if (OPYN_BUILD_PYTHON_BINDINGS)
    if (NOT OPYN_BUILD_UI)
        message(FATAL_ERROR "OPYN_BUILD_PYTHON_BINDINGS requires OPYN_BUILD_UI to be enabled (for now ;))")
    endif()
    add_subdirectory(opynsim)
endif()
