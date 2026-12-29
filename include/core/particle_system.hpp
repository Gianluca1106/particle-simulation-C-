#pragma once
#include <core/particle.hpp>
#include <cstddef>
#include <glm/ext/vector_float3.hpp>
#include <vector>

namespace core {
class ParticleSystem {
  std::vector<float> pos_x{}, pos_y{}, pos_z{};
  std::vector<float> vel_x{}, vel_y{}, vel_z{};
  std::vector<float> mass{};
  std::vector<float> radius{};

public:
  ParticleSystem() = default;

  void add(const core::Particle &element);

  void remove(std::size_t index);

  void set_position(std::size_t index, const glm::vec3 &posizione);

  void set_velocity(std::size_t index, const glm::vec3 &velocita);

  glm::vec3 get_position(std::size_t index) const;

  glm::vec3 get_velocity(std::size_t index) const;

  float get_mass(std::size_t index) const;

  float get_radius(std::size_t index) const;

  void reserve(std::size_t capacity);

  std::size_t capacity() const;

  bool empty() const;

  std::size_t size() const;
};
} // namespace core
