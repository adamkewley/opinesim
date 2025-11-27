# libopinesim

> Unified musculoskeletal modelling codes from simbody, OpenSim, and our team

`libopinesim` is a C and C++ codebase that's designed to combine simbody, OpenSim,
third-party plugins, and our own modifications in a very straightforward way that
minimizes the amount of CMake and setup required to get going. A key philosophy
of `libopinesim` is "make the development and integration experience as easy as feasible".

`libopinesim`'s `CMakeLists.txt` is designed with no dependencies on higher-level cmake
variables or other build targets in `opynsim` (it still has external dependencies on
libBLAS/libLAPACK/spdlog). This makes it possible to build in downstream projects by using
`add_subdirectory`.
