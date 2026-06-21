# opinesim

> An opinionated refactor of [simbody](https://github.com/simbody/simbody) and [opensim-core](https://github.com/opensim-org/opensim-core).

> [!CAUTION]
> This isn't currently intended for public or production use. It's just something that
> I spent a few weeks occasionally hacking away on. Read/use it at your own risk, and
> don't expect stability of support.
>
> The intention of this repo is to demonstrate some ideas about code organization that
> could be upstreamed into Simbody/OpenSim (if I get time).

`opinesim` is an unsupported, opinionated refactor of [simbody](https://github.com/simbody/simbody)
and [opensim-core](https://github.com/opensim-org/opensim-core) that strives to maintain backwards
compatiblity with those projects' algorithms/data files, but with the freedom to break
backwards C++ API compatibility where it makes sense. The motto is: "Make it easy to
build, minimal, but still compatible with existing data files in the ecosystem".


# Building

Requires a typical C++ development stack (e.g. Visual Studio, CLion, cmake + gcc, etc.).

```bash
# Make sure to activate your C++ toolchain environment (e.g. call vcvars64.bat) before doing this

cd third_party && cmake --workflow --preset Development && cd ..
cmake --workflow --preset Development  # or, alternatively, open it in your IDE
```
