option(BUILD_TESTING "enable/disable building test suites" ON)

find_package(LAPACK REQUIRED)
find_package(BLAS REQUIRED)

# Generate `opynsimconfig.h`
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/opynsimconfig.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/libopynsim/opynsimconfig.h
    @ONLY
)

# Create the `libopynsim` library target
file(GLOB_RECURSE LIBOPYNSIM_SOURCES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "*.c*")  # glob all C/C++ files...
list(FILTER LIBOPYNSIM_SOURCES EXCLUDE REGEX "(testing|tests.cpp$)")               # ... but exclude the testing directory/files (handled below)
add_library(libopynsim STATIC ${LIBOPYNSIM_SOURCES})
unset(LIBOPYNSIM_SOURCES)

target_include_directories(libopynsim
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>         # so that `#include <libopynsim/...>` works
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/>           # so that all the other include roots (e.g. `<OpenSim/...>`) work
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated>  # so that generated headers (e.g. `opynsimconfig.h`) are visible
)
target_compile_definitions(libopynsim PUBLIC OPYNSIM_BUILDING_STATIC_LIBRARY=1)  # disable emitting `__declspec(dll{export,import})`
target_compile_features(libopynsim PUBLIC cxx_std_20)
set_target_properties(libopynsim PROPERTIES
    CXX_EXTENSIONS OFF            # disable compiler-specific C++ extensions
    POSITION_INDEPENDENT_CODE ON  # ensure the static library can be linked into a dynamic library (e.g. `opynsim`)
)
target_link_libraries(libopynsim PUBLIC BLAS::BLAS LAPACK::LAPACK)

if(${BUILD_TESTING})
    add_subdirectory(testing)
endif()
