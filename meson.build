project(
  'particle-simulation-engine',
  'cpp',
  version: '0.1.0',
  default_options: [
    'cpp_std=c++23',
    'warning_level=3',
    'buildtype=debug',
  ],
)

cpp = meson.get_compiler('cpp')
inc = include_directories('include')

if cpp.get_id() != 'clang'
  error('This project requires Clang.')
endif

# Dependencies
raylib = dependency('raylib', required: true)
glm = dependency('glm', required: true)
gtest_main = dependency('gtest_main', required: true)
threads = dependency('threads', required: true)

# Boundary test
test_boundary = executable(
  'test_boundary_system',
  [
    'tests/test_boundary_system.cpp',
    'src/physics/boundary_system.cpp',
    'src/core/particle_system.cpp',
  ],
  include_directories: inc,
  dependencies: [glm, gtest_main],
)

test(
  'boundary-system',
  test_boundary,
  suite: 'physics',
)

# Narrow phase test
test_narrow = executable(
  'test_narrow_phase',
  [
    'tests/test_narrow_phase.cpp',
    'src/physics/narrow_phase.cpp',
    'src/core/particle_system.cpp',
  ],
  include_directories: inc,
  dependencies: [glm, gtest_main],
)

test(
  'narrow-phase',
  test_narrow,
  suite: 'physics',
)

# Spatial Hashing test
test_spatial = executable(
  'test_spatial_hashing',
  [
    'tests/test_spatial_hashing.cpp',
    'src/spatial/spatial_hashing.cpp',
  ],
  include_directories: inc,
  dependencies: [glm, gtest_main],
)

test('spatial-hashing', test_spatial, suite: 'physics')

# Impulse solver test
test_impulse = executable(
  'test_impulse_solver',
  [
    'tests/test_impulse_solver.cpp',
    'src/physics/impulse.cpp',
    'src/core/particle_system.cpp',
  ],
  include_directories: inc,
  dependencies: [glm, gtest_main],
)

test('impulse-solver', test_impulse, suite: 'physics')

# Linux dependencies
x11 = cpp.find_library('X11', required: true)
gl = cpp.find_library('GL', required: true)
math = cpp.find_library('m', required: true)
dl = cpp.find_library('dl', required: true)
rt = cpp.find_library('rt', required: true)

# Main executable
simulation = executable(
  'particle_simulation',
  [
    'src/core/main.cpp',
    'src/core/particle_system.cpp',
    'src/physics/integrator.cpp',
    'src/physics/boundary_system.cpp',
  ],
  include_directories: inc,
  dependencies: [
    raylib,
    glm,
    x11,
    gl,
    threads,
    math,
    dl,
    rt,
  ],
  install: false,
)
