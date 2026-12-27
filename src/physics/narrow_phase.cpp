#include <cmath>
#include <cstddef>
#include <glm/ext/vector_float3.hpp>
#include <glm/geometric.hpp>
#include <physics/narrow_phase.hpp>

void phy::narrowPhase::generate_contact(
    const core::ParticleSystem &sistema,
    const std::vector<phy::particlePair> &coppie,
    std::vector<Contact> &contatto) const {
  // FORMULA GENERALE : (Pb - Pa)^2 <= (Ra + Rb)^2

  contatto.clear();

  for (auto &element : coppie) {

    const std::size_t i = element.first;
    const std::size_t j = element.second;

    /*const glm::vec3 dist_sqr =
        (sistema.get_position(i) - sistema.get_position(j)) *
        (sistema.get_position(i) - sistema.get_position(j));*/
    const glm::vec3 pos_i{sistema.get_position(i)};
    const glm::vec3 pos_j{sistema.get_position(j)};
    const glm::vec3 delta = pos_j - pos_i;
    const float dist_sqr = glm::dot(delta, delta);
    /*const float radius_sqr = (sistema.get_radius(i) + sistema.get_radius(j)) *
                             (sistema.get_radius(i) + sistema.get_radius(j));*/

    const float radius_sum{sistema.get_radius(i) + sistema.get_radius(j)};
    const float radius_sqr{radius_sum * radius_sum};

    if (dist_sqr <= radius_sqr) {

      const float distance = sqrt(dist_sqr);
      glm::vec3 normale{1.0f, 0.0f, 0.0f};
      const float penetrazione = radius_sum - distance;

      if (dist_sqr > 0.0f) [[unlikely]] {
        normale = delta / distance;
      }
      contatto.push_back({i, j, normale, penetrazione});
    }
  }
};
