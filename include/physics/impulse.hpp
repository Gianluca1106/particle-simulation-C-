#pragma once
#include "core/particle_system.hpp"
#include <glm/ext/vector_float3.hpp>
#include <glm/geometric.hpp>
#include <include/physics/narrow_phase.hpp>
#include <vector>

namespace phy {
class impulseSolver {
public:
  void resolve_velocity(core::ParticleSystem &sistema,
                        const std::vector<phy::Contact> &contatto,
                        float restitution) const;
  void resolve_position(core::ParticleSystem &sistema,
                        const std::vector<phy::Contact> &contatto) const;
};
} // namespace phy
