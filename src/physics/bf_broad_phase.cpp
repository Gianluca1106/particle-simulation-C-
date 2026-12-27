#include "core/particle_system.hpp"
#include <cstddef>
#include <glm/common.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/geometric.hpp>
#include <physics/bf_broad_phase.hpp>

void phy::BFbroadPhase::produce_candidates(
    const core::ParticleSystem &sistema,
    std::vector<particlePair> &coppie) const {

  // svuoto il buffer
  coppie.clear();

  // check sul sistema per vedere se ci sono coppie valide
  for (std::size_t i{}; i < sistema.size(); ++i) {
    const glm::vec3 pos_i = sistema.get_position(i);

    for (std::size_t j{i + 1}; j < sistema.size(); ++j) {

      const glm::vec3 pos_j = sistema.get_position(j);
      glm::vec3 dist = glm::abs(pos_i - pos_j);
      const float radius = sistema.get_radius(i) + sistema.get_radius(j);
      // sono valide se superano il check del bounding box AABB
      if (dist.x < radius && dist.y < radius && dist.z < radius) {
        coppie.push_back({i, j});
      }
    }
  }
};
