#include <cmath>
#include <cstddef>
#include <glm/ext/vector_float3.hpp>
#include <span>
#include <spatial/spatial_hashing.hpp>
#include <stdexcept>

spt::spatialHashing::spatialHashing(float dim_cella) : cell_size{dim_cella} {
  if (!std::isfinite(dim_cella) || dim_cella <= 0.0f) {
    throw std::invalid_argument(
        "Dimensione cella troppo grande o troppo piccola");
  }
}

void spt::spatialHashing::clear() { grid.clear(); };

spt::Cell spt::spatialHashing::get_cell(const glm::vec3 &position) const {

  // faccio una lambda per rendere il tutto meno verboso
  auto get_idx = [&](float idx) {
    return static_cast<int>(std::floor(idx / spatialHashing::cell_size));
  };

  int pos_x = get_idx(position.x);
  int pos_y = get_idx(position.y);
  int pos_z = get_idx(position.z);

  Cell cella{pos_x, pos_y, pos_z};
  return cella;
}

void spt::spatialHashing::insert(const glm::vec3 &vector, std::size_t index) {
  Cell cella{spatialHashing::get_cell(vector)};
  grid[cella].push_back(index);
}

std::span<const std::size_t>
spt::spatialHashing::get_particles(const Cell &cella) const {
  if (!grid.contains(cella)) {
    return {};
  }

  return grid.at(cella);
}
