#include <cstddef>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <physics/integrator.hpp>

void phy::Integrator::update_position() {

  std::size_t dim{sistema.size()};
  const glm::vec3 gravita{config.gravity};
  const float timestep{config.delta_t};

  for (std::size_t i{}; i < dim; ++i) {
    glm::vec3 posizione = sistema.get_position(i);
    glm::vec3 velocita = sistema.get_velocity(i);

    // MEOTDO VERLET
    glm::vec3 new_position = posizione + velocita * timestep +
                             (gravita * timestep * timestep) * 0.5f;

    sistema.set_position(i, new_position);
  }
}

void phy::Integrator::update_velocity() {

  std::size_t dim{sistema.size()};
  const glm::vec3 gravita{config.gravity};
  const float timestep{config.delta_t};

  for (std::size_t i{}; i < dim; ++i) {
    glm::vec3 velocita = sistema.get_velocity(i);

    // MEOTDO VERLET
    glm::vec3 new_velocity = velocita + (gravita + gravita) * timestep * 0.5f;

    sistema.set_velocity(i, new_velocity);
  }
}
