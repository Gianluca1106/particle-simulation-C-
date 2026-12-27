#pragma once
#include <core/particle_system.hpp>
#include <core/simulation_config.hpp>
#include <cstddef>
#include <vector>

namespace phy {
struct particlePair {
  std::size_t first{};
  std::size_t second{};
};

class BFbroadPhase {
public:
  void produce_candidates(const core::ParticleSystem &sistema,
                          std::vector<particlePair> &coppie) const;
};
} // namespace phy
