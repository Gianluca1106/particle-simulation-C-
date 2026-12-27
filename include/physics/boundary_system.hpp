#pragma once
#include <core/particle_system.hpp>
#include <core/simulation_config.hpp>

namespace phy {
class BoundarySystem {
public:
  BoundarySystem() = default;

  void resolve(core::ParticleSystem &primo,
               const core::SimulationConfig &secondo) const;
};
} // namespace phy
