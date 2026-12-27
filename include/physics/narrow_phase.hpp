#pragma once
#include "core/particle_system.hpp"
#include "physics/bf_broad_phase.hpp"
#include <cstddef>
#include <glm/ext/vector_float3.hpp>
#include <vector>
namespace phy {
struct Contact {
  std::size_t first{};
  std::size_t second{};
  glm::vec3 normal{};
  float penetration{};
};

class narrowPhase {
public:
  void generate_contact(const core::ParticleSystem &sistema,
                        const std::vector<phy::particlePair> &coppie,
                        std::vector<Contact> &contatto) const;
};
} // namespace phy
