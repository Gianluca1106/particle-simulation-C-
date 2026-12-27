#include <algorithm>
#include <cstddef>
#include <gtest/gtest.h>
#include <limits>
#include <span>
#include <spatial/spatial_hashing.hpp>
#include <stdexcept>
#include <vector>

class SpatialHashTest : public ::testing::Test {
protected:
  spt::spatialHashing grid{1.0f};
};

// 1. Conversione delle coordinate positive
TEST_F(SpatialHashTest, PositionToCell) {
  const glm::vec3 position{1.2f, 2.7f, 0.3f};

  const spt::Cell result = grid.get_cell(position);

  EXPECT_EQ(result, (spt::Cell{1, 2, 0}));
}

// 2. Gestione delle coordinate negative
TEST_F(SpatialHashTest, NegativeCoordinates) {
  const glm::vec3 position{-1.5f, 2.5f, 0.5f};

  const spt::Cell result = grid.get_cell(position);

  EXPECT_EQ(result, (spt::Cell{-2, 2, 0}));
}

// 3. Inserimento di una particella
TEST_F(SpatialHashTest, InsertParticle) {
  grid.insert({0.2f, 0.3f, 0.4f}, 5);

  const std::span<const std::size_t> particles = grid.get_particles({0, 0, 0});

  ASSERT_FALSE(particles.empty());
  ASSERT_EQ(particles.size(), 1);
  EXPECT_EQ(particles[0], 5);
}

// 4. Più particelle nella stessa cella
TEST_F(SpatialHashTest, MultipleParticlesSameCell) {
  grid.insert({0.1f, 0.2f, 0.3f}, 0);
  grid.insert({0.7f, 0.8f, 0.9f}, 1);
  grid.insert({0.4f, 0.5f, 0.6f}, 2);

  const std::span<const std::size_t> particles = grid.get_particles({0, 0, 0});

  ASSERT_EQ(particles.size(), 3);
  EXPECT_TRUE(std::ranges::equal(particles, std::vector<std::size_t>{0, 1, 2}));
}

// 5. Particelle in celle differenti
TEST_F(SpatialHashTest, DifferentCells) {
  grid.insert({0.2f, 0.2f, 0.2f}, 0);
  grid.insert({1.2f, 0.2f, 0.2f}, 1);

  const std::span<const std::size_t> first = grid.get_particles({0, 0, 0});
  const std::span<const std::size_t> second = grid.get_particles({1, 0, 0});

  ASSERT_FALSE(first.empty());
  ASSERT_FALSE(second.empty());

  ASSERT_EQ(first.size(), 1);
  ASSERT_EQ(second.size(), 1);

  EXPECT_TRUE(std::ranges::equal(first, std::vector<std::size_t>{0}));
  EXPECT_TRUE(std::ranges::equal(second, std::vector<std::size_t>{1}));
}

// 6. Ricerca di una cella vuota
TEST_F(SpatialHashTest, EmptyCell) {
  const std::span<const std::size_t> particles = grid.get_particles({5, 5, 5});

  EXPECT_TRUE(particles.empty());
}

// 7. Svuotamento della griglia
TEST_F(SpatialHashTest, ClearGrid) {
  grid.insert({0.2f, 0.2f, 0.2f}, 0);

  grid.clear();

  const std::span<const std::size_t> particles = grid.get_particles({0, 0, 0});

  EXPECT_TRUE(particles.empty());
}

// 8. Dimensione della cella non valida
TEST(SpatialHashConstructorTest, InvalidCellSize) {
  const float infinity = std::numeric_limits<float>::infinity();
  const float nan = std::numeric_limits<float>::quiet_NaN();

  EXPECT_THROW(spt::spatialHashing(0.0f), std::invalid_argument);
  EXPECT_THROW(spt::spatialHashing(-1.0f), std::invalid_argument);
  EXPECT_THROW(spt::spatialHashing{infinity}, std::invalid_argument);
  EXPECT_THROW(spt::spatialHashing{nan}, std::invalid_argument);
}
