# greet

A tiny C++17 static library, built for Linux and Windows from one repository. It is the shared dependency that `project-app-b` consumes.

```cpp
#include "greet/greet.h"

greet::message("CI");  // "Hello, CI!"
greet::platform();     // "linux" or "windows"
```

## Pipeline

`.cicd/pipeline.yaml` declares two independent stages, each with its own Dockerfile and explicit platform:

| Stage | Dockerfile | Platform | Toolchain |
| --- | --- | --- | --- |
| `build-linux` | `Dockerfile.linux` | `linux/amd64` | GCC 14 (`gcc:14-bookworm`) |
| `build-windows` | `Dockerfile.windows` | `windows/amd64` | MinGW-w64 GCC (w64devkit) on Windows Server Core |

Each stage compiles `src/greet.cpp` into `libgreet.a`, builds and runs `src/test_greet.cpp` against it, and preserves the library. The `mrdalrymple/greet` package `0.1.0` contains:

```
include/greet/greet.h
linux/libgreet.a
windows/libgreet.a
```

The Windows library is built with MinGW rather than MSVC to keep the image small, so consumers on Windows must link it with the same toolchain.

## Docker engines

Docker Desktop exposes either its Linux or its Windows engine at a time. A run of this repo needs both, so one stage fails with a platform error unless compatible Linux and Windows Docker contexts are both reachable (see `docker.contexts` in the tool's workspace config).

## Build locally (Linux)

```sh
docker build -f Dockerfile.linux -t greet-linux .
docker run --rm -v "$PWD:/workspace" -w /workspace greet-linux sh -ec '
  mkdir -p build
  g++ -std=c++17 -Iinclude -c src/greet.cpp -o build/greet.o
  ar rcs build/libgreet.a build/greet.o
  g++ -std=c++17 -Iinclude src/test_greet.cpp build/libgreet.a -o build/test_greet
  ./build/test_greet'
```
