#include <cstddef>
#include <glm/ext/vector_float3.hpp>
#include <physics/boundary_system.hpp>

void phy::BoundarySystem::resolve(core::ParticleSystem &sistema,
                                  const core::SimulationConfig &config) const {

  const std::size_t dim{sistema.size()};
  glm::vec3 min{config.B_min};
  glm::vec3 max{config.B_max};
  float e{config.restitution};

  for (std::size_t i{}; i < dim; ++i) {
    glm::vec3 position{sistema.get_position(i)};
    glm::vec3 velocity{sistema.get_velocity(i)};
    float r{sistema.get_radius(i)};

    // controllo che la posizione sia sempre dentro il dominio
    // asse x
    // REFACTORING
    for (int j{}; j < 3; ++j) {
      if (position[j] < min[j] + r) {
        position[j] = min[j] + r;

        if (velocity[j] < 0.0f) {
          velocity[j] = -e * velocity[j];
        }
      } else if (position[j] > max[j] - r) {
        position[j] = max[j] - r;

        if (velocity[j] > 0.0f) {
          velocity[j] = -e * velocity[j];
        }
      }
    }

    sistema.set_position(i, position);
    sistema.set_velocity(i, velocity);
  }
}
