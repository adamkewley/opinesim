include(GNUInstallDirs) # CMAKE_INSTALL_LIBDIR, _INCLUDEDIR, etc.

option(BUILD_TESTING "enable/disable building test suites" ON)

# BLAS/LAPACK: prefer using OpenBLAS if it has been installed
# on the `CMAKE_PREFIX_PATH`, because the caller _probably_
# wants the build to use that
foreach(_prefix IN LISTS CMAKE_PREFIX_PATH)
    if(EXISTS "${_prefix}/${CMAKE_INSTALL_LIBDIR}/cmake/OpenBLAS/OpenBLASConfig.cmake")
        find_package(OpenBLAS REQUIRED CONFIG)

        # Alias FindBLAS/FindLAPACK targets
        add_library(BLAS::BLAS INTERFACE IMPORTED)
        add_library(LAPACK::LAPACK INTERFACE IMPORTED)
        set_target_properties(BLAS::BLAS PROPERTIES INTERFACE_LINK_LIBRARIES OpenBLAS::OpenBLAS)
        set_target_properties(LAPACK::LAPACK PROPERTIES INTERFACE_LINK_LIBRARIES OpenBLAS::OpenBLAS)

        break()
    endif()
endforeach()
if(NOT OpenBLAS_FOUND)
    # Fall back to system-provided BLAS/LAPACK
    find_package(BLAS    REQUIRED)
    find_package(LAPACK  REQUIRED)
endif()
find_package(LAPACK REQUIRED)
find_package(BLAS REQUIRED)

# Generate `opinesimconfig.h`
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/opinesimconfig.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/libopinesim/opinesimconfig.h
    @ONLY
)

# Create the `opinesim` library target
file(GLOB_RECURSE LIBOPINESIM_SOURCES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "*.c*")  # glob all C/C++ files...
list(FILTER LIBOPINESIM_SOURCES EXCLUDE REGEX "tests")                              # ... but exclude the testing directory/files (handled below)
add_library(opinesim STATIC ${LIBOPINESIM_SOURCES})
unset(LIBOPINESIM_SOURCES)

target_include_directories(opinesim PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>         # so that `#include <libopinesim/...>` works
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/>           # so that all the other include roots (e.g. `<OpenSim/...>`) work
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated>  # so that generated headers (e.g. `opinesimconfig.h`) are visible
    $<INSTALL_INTERFACE:include/simbody>
)
target_compile_definitions(opinesim PUBLIC OPINESIM_BUILDING_STATIC_LIBRARY=1)  # disable emitting `__declspec(dll{export,import})`
target_compile_features(opinesim PUBLIC cxx_std_20)
set_target_properties(opinesim PROPERTIES
    CXX_EXTENSIONS OFF            # disable compiler-specific C++ extensions
    POSITION_INDEPENDENT_CODE ON  # ensure the static library can be linked into a dynamic library
)
target_link_libraries(opinesim PUBLIC BLAS::BLAS LAPACK::LAPACK)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

# Installation
if(TRUE)
    include(CMakePackageConfigHelpers)  # configure_package_config_file

    # Install generated `opinesimconfig.h`
    install(
        FILES "${CMAKE_CURRENT_BINARY_DIR}/generated/libopinesim/opinesimconfig.h"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/libopinesim"
        COMPONENT
        opinesim-cpp
    )

    # Install all of `libopinesim`'s header files (excl. tests)
    install(
        DIRECTORY   "${CMAKE_CURRENT_SOURCE_DIR}/"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/libopinesim"
        COMPONENT opinesim-cpp
        FILES_MATCHING PATTERN "*.h"
        PATTERN "tests" EXCLUDE
        PATTERN "cmake" EXCLUDE
    )

    # Install `libopinesim` library target
    install(TARGETS opinesim EXPORT opinesimTargets COMPONENT opinesim-cpp)
    install(EXPORT opinesimTargets DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/opinesim" COMPONENT opinesim-cpp)

    # Generate + install an `opinesimConfig.cmake` file
    configure_package_config_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/opinesimConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/generated/opinesimConfig.cmake"
        INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/opinesim"
    )
    install(
        FILES "${CMAKE_CURRENT_BINARY_DIR}/generated/opinesimConfig.cmake"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/opinesim"
        COMPONENT
        opinesim-cpp
    )
endif()
