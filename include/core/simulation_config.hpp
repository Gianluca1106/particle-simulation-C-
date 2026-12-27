#pragma once
#include <glm/ext/scalar_int_sized.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/glm.hpp>

namespace core {
struct SimulationConfig {
  glm::vec3 gravity{0.0f, 0.0f, -9.81f};
  float delta_t{1.0f / 120.0f};
  glm::vec3 B_min{-10.0f, -10.0f, 0.0f};
  glm::vec3 B_max{10.0f, 10.0f, 20.0f};
  float restitution{0.8f};
};
} // namespace core
