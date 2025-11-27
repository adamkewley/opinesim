cmake_minimum_required(VERSION 3.10)
project(opynsim-dependencies)

# -------------- gather user-facing build cache vars ---------------- #

set(OPYNDEPS_BUILD_OSC_TRANSITIVE_DEPS ON CACHE BOOL "enable building opensim-creator's transitive dependencies")
set(OPYNDEPS_BUILD_CATCH2 ON CACHE BOOL "enable building + installing Catch2 test library (legacy, for OpenSim)")
# no nanobind: it's used via `add_submodule`
# no opensim-creator: it's used via `add_submodule`
set(OPYNDEPS_BUILD_ROBIN_MAP ON CACHE BOOL "enable building robin map from source (used by nanobind)")
set(OPYNDEPS_BUILD_ALWAYS OFF CACHE BOOL "set BUILD_ALWAYS on all dependency targets, useful when editing dependencies")

set(CMAKE_POSITION_INDEPENDENT_CODE ON)  # required for `opynsim`, which builds as a shared object

include(ExternalProject)  # ExternalProject_Add
include(GNUInstallDirs)  # CMAKE_INSTALL_LIBDIR

# setup `OPYNDEPS_DEPENDENCY_CMAKE_ARGS`
#
# these are cache args that should be forwarded to external dependency projects
if(TRUE)
    set(OPYNDEPS_FORWARDED_VARS

        CMAKE_CXX_COMPILER
        CMAKE_C_COMPILER
        CMAKE_CXX_FLAGS
        CMAKE_CXX_FLAGS_DEBUG
        CMAKE_CXX_FLAGS_MINSIZEREL
        CMAKE_CXX_FLAGS_RELEASE
        CMAKE_CXX_FLAGS_RELWITHDEBINFO
        CMAKE_CXX_VISIBILITY_PRESET
        CMAKE_C_FLAGS
        CMAKE_C_FLAGS_DEBUG
        CMAKE_C_FLAGS_MINSIZEREL
        CMAKE_C_FLAGS_RELEASE
        CMAKE_C_FLAGS_RELWITHDEBINFO
        CMAKE_C_VISIBILITY_PRESET
        CMAKE_BUILD_TYPE
        CMAKE_INSTALL_PREFIX
        CMAKE_TOOLCHAIN_FILE
        CMAKE_OSX_SYSROOT
        CMAKE_OSX_DEPLOYMENT_TARGET
        CMAKE_OSX_ARCHITECTURES
        CMAKE_POSITION_INDEPENDENT_CODE
    )
    foreach(OPYNDEPS_FORWARDED_VAR IN LISTS OPYNDEPS_FORWARDED_VARS)
        if (DEFINED ${OPYNDEPS_FORWARDED_VAR})
            list(APPEND OPYNDEPS_DEPENDENCY_CMAKE_ARGS -D${OPYNDEPS_FORWARDED_VAR}:STRING=${${OPYNDEPS_FORWARDED_VAR}})
        endif()
    endforeach()
    unset(OPYNDEPS_FORWARDED_VARS)
endif()

if(${OPYNDEPS_BUILD_OSC_TRANSITIVE_DEPS})
    set(OSCDEPS_BUILD_LIBOSIM OFF CACHE BOOL "Build libosim, which is a redundant copy of opynsim (for now)")
    set(OSCDEPS_BUILD_SPDLOG  OFF CACHE BOOL "Build spdlog, which is unused by libopynsim")
    add_subdirectory(opensim-creator/third_party)
endif()

if(${OPYNDEPS_BUILD_CATCH2})
    ExternalProject_Add(Catch2
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Catch2
        BUILD_ALWAYS ${OPYNDEPS_BUILD_ALWAYS}
        CMAKE_CACHE_ARGS
            ${OPYNDEPS_DEPENDENCY_CMAKE_ARGS}
    )
endif()

if(${OPYNDEPS_BUILD_ROBIN_MAP})
    ExternalProject_Add(robin-map
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/robin-map
        BUILD_ALWAYS ${OPYNDEPS_BUILD_ALWAYS}
        CMAKE_CACHE_ARGS
            ${OPYNDEPS_DEPENDENCY_CMAKE_ARGS}
    )
endif()
