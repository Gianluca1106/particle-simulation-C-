#pragma once
#include <core/particle_system.hpp>
#include <core/simulation_config.hpp>

namespace phy {
class Integrator {
public:
  explicit Integrator(core::ParticleSystem &primo,
                      const core::SimulationConfig &secondo)
      : sistema{primo}, config{secondo} {};

  void update_position();

  void update_velocity();

private:
  core::ParticleSystem &sistema;
  const core::SimulationConfig &config;
};
} // namespace phy
