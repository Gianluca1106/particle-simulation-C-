#include <core/particle_system.hpp>
#include <cstddef>
#include <glm/ext/vector_float3.hpp>
#include <vector>

void core::ParticleSystem::add(const core::Particle &element) {
  pos_x.emplace_back(element.position.x);
  pos_y.emplace_back(element.position.y);
  pos_z.emplace_back(element.position.z);
  vel_x.emplace_back(element.velocity.x);
  vel_y.emplace_back(element.velocity.y);
  vel_z.emplace_back(element.velocity.z);
  mass.emplace_back(element.mass);
  radius.emplace_back(element.radius);
}

void core::ParticleSystem::remove(std::size_t index) {
  if ((index >= 0) && (index < pos_x.size())) {
    pos_x.erase(pos_x.begin() + index);
    pos_y.erase(pos_y.begin() + index);
    pos_z.erase(pos_z.begin() + index);
    vel_x.erase(vel_x.begin() + index);
    vel_y.erase(vel_y.begin() + index);
    vel_z.erase(vel_z.begin() + index);
    mass.erase(mass.begin() + index);
    radius.erase(radius.begin() + index);
  }
}

void core::ParticleSystem::set_position(std::size_t indice,
                                        const glm::vec3 &posizione) {
  pos_x.at(indice) = posizione.x;
  pos_y.at(indice) = posizione.y;
  pos_z.at(indice) = posizione.z;
}

void core::ParticleSystem::set_velocity(std::size_t indice,
                                        const glm::vec3 &velocita) {
  vel_x.at(indice) = velocita.x;
  vel_y.at(indice) = velocita.y;
  vel_z.at(indice) = velocita.z;
}

glm::vec3 core::ParticleSystem::get_position(std::size_t index) const {
  glm::vec3 position{};
  position.x = pos_x.at(index);
  position.y = pos_y.at(index);
  position.z = pos_z.at(index);

  return position;
}

glm::vec3 core::ParticleSystem::get_velocity(std::size_t index) const {
  glm::vec3 velocity{};
  velocity.x = vel_x.at(index);
  velocity.y = vel_y.at(index);
  velocity.z = vel_z.at(index);

  return velocity;
}

float core::ParticleSystem::get_mass(std::size_t index) const {
  return mass.at(index);
}

float core::ParticleSystem::get_radius(std::size_t index) const {
  return radius.at(index);
}

void core::ParticleSystem::reserve(std::size_t capacity) {
  pos_x.reserve(capacity);
  pos_y.reserve(capacity);
  pos_z.reserve(capacity);
  vel_x.reserve(capacity);
  vel_y.reserve(capacity);
  vel_z.reserve(capacity);
  mass.reserve(capacity);
  radius.reserve(capacity);
}

std::size_t core::ParticleSystem::capacity() const { return pos_x.capacity(); }

bool core::ParticleSystem::empty() const { return pos_x.empty(); }

std::size_t core::ParticleSystem::size() const { return pos_x.size(); }
