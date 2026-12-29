#include <glm/ext/vector_float3.hpp>
#include <glm/geometric.hpp>
#include <include/physics/impulse.hpp>

void phy::impulseSolver::resolve_velocity(
    core::ParticleSystem &sistema, const std::vector<phy::Contact> &contatto,
    float restitution) const {
  for (const auto &elemento : contatto) {
    glm::vec3 par_A_vel{sistema.get_velocity(elemento.first)};
    glm::vec3 par_B_vel{sistema.get_velocity(elemento.second)};

    // velocità relativa
    glm::vec3 rel_vel = par_B_vel - par_A_vel;

    // velocità normale
    float nor_vel = glm::dot(rel_vel, elemento.normal);

    if (nor_vel < 0) {
      // CALCOLO IMPULSO
      const float inv_mass_A = 1.0f / sistema.get_mass(elemento.first);
      const float inv_mass_B = 1.0f / sistema.get_mass(elemento.second);

      const float impulse =
          -((1 + restitution) * nor_vel) / (inv_mass_A + inv_mass_B);

      // aggiorno le velocità
      par_A_vel -= impulse * inv_mass_A * elemento.normal;
      par_B_vel += impulse * inv_mass_B * elemento.normal;

      sistema.set_velocity(elemento.first, par_A_vel);
      sistema.set_velocity(elemento.second, par_B_vel);
    }
  }
}

void phy::impulseSolver::resolve_position(
    core::ParticleSystem &sistema,
    const std::vector<phy::Contact> &contatto) const {
  for (const auto &elemento : contatto) {
    glm::vec3 pos_A_par{sistema.get_position(elemento.first)};
    glm::vec3 pos_B_par{sistema.get_position(elemento.second)};

    const float radius_A{sistema.get_radius(elemento.first)};
    const float radius_B{sistema.get_radius(elemento.second)};

    const float mass_A{sistema.get_mass(elemento.first)};
    const float mass_B{sistema.get_mass(elemento.second)};
    const float inv_mass_A{1 / mass_A};
    const float inv_mass_B{1 / mass_B};
    const float distance{glm::length(pos_B_par - pos_A_par)};

    // aggiorno le posizioni
    pos_A_par -= inv_mass_A / (inv_mass_A + inv_mass_B) *
                 (radius_A + radius_B - distance) * elemento.normal;

    pos_B_par += inv_mass_B / (inv_mass_A + inv_mass_B) *
                 (radius_A + radius_B - distance) * elemento.normal;

    sistema.set_position(elemento.first, pos_A_par);
    sistema.set_position(elemento.second, pos_B_par);
  }
}
