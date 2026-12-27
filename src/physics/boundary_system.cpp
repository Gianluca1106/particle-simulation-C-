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
    if (position.x < min.x + r) {
      position.x = min.x + r;

      if (velocity.x < 0.0f) {
        velocity.x = -e * velocity.x;
      }
    } else if (position.x > max.x - r) {
      position.x = max.x - r;

      if (velocity.x > 0.0f) {
        velocity.x = -e * velocity.x;
      }
    }

    // asse y
    if (position.y < min.y + r) {
      position.y = min.y + r;

      if (velocity.y < 0.0f) {
        velocity.y = -e * velocity.y;
      }
    } else if (position.y > max.y - r) {
      position.y = max.y - r;

      if (velocity.y > 0.0f) {
        velocity.y = -e * velocity.y;
      }
    }

    // asse z
    if (position.z < min.z + r) {
      position.z = min.z + r;

      if (velocity.z < 0.0f) {
        velocity.z = -e * velocity.z;
      }
    } else if (position.z > max.z - r) {
      position.z = max.z - r;

      if (velocity.z > 0.0f) {
        velocity.z = -e * velocity.z;
      }
    }

    sistema.set_position(i, position);
    sistema.set_velocity(i, velocity);
  }
}
