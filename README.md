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

## Build

### Debug

meson setup build-debug --native-file=native-clang.ini --buildtype=debug
meson compile -C build-debug

### Release

meson setup build-release --native-file=native-clang.ini --buildtype=release
meson compile -C build-release

## Tests

meson test -C build-debug --print-errorlogs

## License

[Specify license]
