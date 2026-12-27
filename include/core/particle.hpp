#pragma once
#include <glm/ext/vector_float3.hpp>

namespace core {
struct Particle {
  glm::vec3 position{};
  glm::vec3 velocity{};
  float mass{};
  float radius{};
};
} // namespace core
