# opinesim

> An opinionated refactor of [simbody](https://github.com/simbody/simbody) and [opensim-core](https://github.com/opensim-org/opensim-core).

> [!CAUTION]
> This isn't currently intended for public or production use. It's just something that
> I'm hacking away on. Read/use it at your own risk, and don't expect stability of support.

`opinesim` is an unsupported, opinionated refactor of [simbody](https://github.com/simbody/simbody)
and [opensim-core](https://github.com/opensim-org/opensim-core) that strives to maintain backwards
compatiblity with those projects' algorithms/data files, but with the freedom to break
backwards C++ API compatibility where it makes sense. The motto is: "Make it easy to
build, minimal, but still compatible with existing data files in the ecosystem".


# Building

Requires a typical C++ development stack (e.g. Visual Studio, CLion, cmake + gcc, etc.).

```bash
# Make sure to activate your C++ toolchain environment (e.g. call vcvars64.bat) before doing this

cd third_party && cmake --workflow --preset OpineSim_third-party_Development && cd ..
cmake --workflow --preset OpineSim_Development  # or, alternatively, open it in your IDE
```
