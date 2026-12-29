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

inc = include_directories('include')

# --------------------------------------------------
# Dependencies
# --------------------------------------------------

glm = dependency('glm', required: true)
raylib = dependency('raylib', required: true)
gtest = dependency('gtest', main: true, required: true)

# Threads è una dipendenza portabile gestita da Meson.
threads = dependency('threads', required: true)

# --------------------------------------------------
# Engine library
# --------------------------------------------------

engine_sources = files(
  'src/core/particle_system.cpp',
  'src/physics/bf_broad_phase.cpp',
  'src/physics/boundary_system.cpp',
  'src/physics/impulse.cpp',
  'src/physics/integrator.cpp',
  'src/physics/narrow_phase.cpp',
  'src/spatial/spatial_hashing.cpp',
)

engine = static_library(
  'particle_engine',
  engine_sources,
  include_directories: inc,
  dependencies: [glm, threads],
)

engine_dep = declare_dependency(
  link_with: engine,
  include_directories: inc,
  dependencies: [glm, threads],
)

# --------------------------------------------------
# Main application
# --------------------------------------------------

simulation = executable(
  'particle_simulation',
  'src/core/main.cpp',
  dependencies: [
    engine_dep,
    raylib,
  ],
  install: false,
)

# --------------------------------------------------
# Tests
# --------------------------------------------------

test_sources = {
  'boundary-system': 'tests/test_boundary_system.cpp',
  'integrator': 'tests/test_integrator.cpp',
  'impulse-solver': 'tests/test_impulse_solver.cpp',
  'narrow-phase': 'tests/test_narrow_phase.cpp',
  'spatial-hashing': 'tests/test_spatial_hashing.cpp',
}

foreach test_name, test_source : test_sources
  test_exe = executable(
    'test_' + test_name,
    test_source,
    dependencies: [
      engine_dep,
      gtest,
    ],
  )

  test(
    test_name,
    test_exe,
    suite: 'physics',
  )
endforeach
