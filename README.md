# Hello World

A minimal C++17 program built as a Linux executable by the CI/CD pipeline.

## Build locally

With a C++17 compiler installed:

```sh
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/main.cpp -o build/hello-world
./build/hello-world
```

The pipeline definition is in `.cicd/pipeline.yaml`. It builds the executable in a GCC container, preserves it as a stage output, and packages it as `mrdalrymple/hello-world` version `0.1.0`.
