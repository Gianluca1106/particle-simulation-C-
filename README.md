<p align="center">
  <img src="assets/particle-sim-logo.svg " width="180">
</p>

# Particle Simulation Engine (v.0.1.0)

![C++23](https://img.shields.io/badge/C%2B%2B-23-blue)
![License](https://img.shields.io/badge/License-MIT-green)
![Build](https://img.shields.io/badge/Build-Meson-blueviolet)

A 3D particle simulation engine written in modern C++. Currently we only support Raylib as a graphics API and still no multithreading. This is still a project in development.

## Features

- SoA particle storage
- Velocity Verlet integration
- Boundary collision handling
- Sphere-sphere collision detection
- Spatial hashing
- SIMD optimizations (planned)
- Multithreading (planned)

## Technologies

- C++23
- Clang
- Meson
- Ninja
- GLM
- raylib
- GoogleTest

## Requirements

- Clang
- Meson
- Ninja
- GLM
- raylib
- GoogleTest

## Dependencies and Build System

This project uses **Conan 2** for dependency management and **Meson** with **Ninja** as its build system.

External dependencies:

- [GLM](https://github.com/g-truc/glm) — 3D mathematics.
- [raylib](https://www.raylib.com/) — rendering and visualization.
- [GoogleTest](https://github.com/google/googletest) — unit testing.

### Prerequisites

- A C++23-compatible compiler.
- Python 3.14.
- Conan 2.
- Meson.
- Ninja.

### Build

Install the dependencies:

```bash
conan install . -of build-debug/conan --build=missing -s:h build_type=Debug
```

Configure the project:

```bash
meson setup build-debug \
    --native-file build-debug/conan/conan_meson_native.ini
```

Compile:

```bash
meson compile -C build-debug
```

Run the tests:

```bash
meson test -C build-debug --print-errorlogs
```

Conan resolves and provides the external dependencies, while Meson manages project configuration and compilation. Ninja executes the build.

## Debug

```bash
meson setup build-debug --native-file=native-clang.ini --buildtype=debug
meson compile -C build-debug
```

## Release

```bash
meson setup build-release --native-file=native-clang.ini --buildtype=release
meson compile -C build-release
```

## License

[Specify license]
