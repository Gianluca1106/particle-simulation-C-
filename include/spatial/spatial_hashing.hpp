#pragma once
#include <cstddef>
#include <functional>
#include <glm/ext/vector_float3.hpp>
#include <span>
#include <unordered_map>
#include <vector>

namespace spt {

struct Cell {
  int x{};
  int y{};
  int z{};

  bool operator==(const Cell &other) const = default;
};

struct CellHash {
  std::size_t operator()(const Cell &other) const {
    std::size_t seme{};

    // algoritmo hash combininig
    auto combine = [&](std::size_t v) {
      seme ^= v * 0x9e3779b9 + (seme << 6) + (seme >> 2);
    };

    combine(std::hash<int>{}(other.x));
    combine(std::hash<int>{}(other.y));
    combine(std::hash<int>{}(other.z));

    return static_cast<std::size_t>(seme);
  };
};

class spatialHashing {
public:
  explicit spatialHashing(float dim_cella);

  void clear();

  void insert(const glm::vec3 &vector, std::size_t index);

  [[nodiscard]]
  Cell get_cell(const glm::vec3 &position) const;

  [[nodiscard]]
  std::span<const std::size_t> get_particles(const Cell &cella) const;

private:
  float cell_size{};
  std::unordered_map<Cell, std::vector<std::size_t>, CellHash> grid{};
};
} // namespace spt
