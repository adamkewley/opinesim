option(BUILD_TESTING "enable/disable building test suites" ON)

find_package(LAPACK REQUIRED)
find_package(BLAS REQUIRED)

# Generate `opinesimconfig.h`
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/opinesimconfig.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/libopinesim/opinesimconfig.h
    @ONLY
)

# Create the `libopinesim` library target
file(GLOB_RECURSE LIBOPINESIM_SOURCES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "*.c*")  # glob all C/C++ files...
list(FILTER LIBOPINESIM_SOURCES EXCLUDE REGEX "(testing|tests.cpp$)")               # ... but exclude the testing directory/files (handled below)
add_library(libopinesim STATIC ${LIBOPINESIM_SOURCES})
unset(LIBOPINESIM_SOURCES)

target_include_directories(libopinesim
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>         # so that `#include <libopinesim/...>` works
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/>           # so that all the other include roots (e.g. `<OpenSim/...>`) work
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated>  # so that generated headers (e.g. `opinesimconfig.h`) are visible
)
target_compile_definitions(libopinesim PUBLIC OPINESIM_BUILDING_STATIC_LIBRARY=1)  # disable emitting `__declspec(dll{export,import})`
target_compile_features(libopinesim PUBLIC cxx_std_20)
set_target_properties(libopinesim PROPERTIES
    CXX_EXTENSIONS OFF            # disable compiler-specific C++ extensions
    POSITION_INDEPENDENT_CODE ON  # ensure the static library can be linked into a dynamic library
)
target_link_libraries(libopinesim PUBLIC BLAS::BLAS LAPACK::LAPACK)

if(${BUILD_TESTING})
    add_subdirectory(testing)
endif()
