#include "core/particle_system.hpp"
#include "core/simulation_config.hpp"
#include "physics/boundary_system.hpp"
#include <glm/vec3.hpp>
#include <gtest/gtest.h>

namespace core {
class BoundarySystemTest : public ::testing::Test {
protected:
  core::ParticleSystem particles{};
  phy::BoundarySystem boundary{};
  core::SimulationConfig config{};

  void SetUp() override { config = SimulationConfig{}; }

  void add_particle(glm::vec3 position, glm::vec3 velocity,
                    float radius = 0.5f) {
    particles.add(Particle{.position = position,
                           .velocity = velocity,
                           .mass = 1.0f,
                           .radius = radius});
  }
};

// 1. Particella interna: nessuna modifica
TEST_F(BoundarySystemTest, ParticleInsideDomain) {
  add_particle({1.0f, 2.0f, 10.0f}, {1.0f, 2.0f, 3.0f});
  boundary.resolve(particles, config);

  const auto position = particles.get_position(0);
  const auto velocity = particles.get_velocity(0);

  EXPECT_FLOAT_EQ(position.x, 1.0f);
  EXPECT_FLOAT_EQ(position.y, 2.0f);
  EXPECT_FLOAT_EQ(position.z, 10.0f);

  EXPECT_FLOAT_EQ(velocity.x, 1.0f);
  EXPECT_FLOAT_EQ(velocity.y, 2.0f);
  EXPECT_FLOAT_EQ(velocity.z, 3.0f);
}

// 2. Collisione con la parete X negativa
TEST_F(BoundarySystemTest, CollisionNegativeX) {
  add_particle({-10.2f, 0.0f, 10.0f}, {-2.0f, 0.0f, 0.0f});

  boundary.resolve(particles, config);

  EXPECT_FLOAT_EQ(particles.get_position(0).x, -9.5f);
  EXPECT_FLOAT_EQ(particles.get_velocity(0).x, 1.6f);
}

// 3. Collisione con la parete X positiva
TEST_F(BoundarySystemTest, CollisionPositiveX) {
  add_particle({10.2f, 0.0f, 10.0f}, {2.0f, 0.0f, 0.0f});

  boundary.resolve(particles, config);

  EXPECT_FLOAT_EQ(particles.get_position(0).x, 9.5f);
  EXPECT_FLOAT_EQ(particles.get_velocity(0).x, -1.6f);
}

// 4. Collisione con il pavimento (asse Z, quota minima)
TEST_F(BoundarySystemTest, CollisionFloor) {
  add_particle({0.0f, 0.0f, 0.2f}, {0.0f, 0.0f, -4.0f});

  boundary.resolve(particles, config);

  EXPECT_FLOAT_EQ(particles.get_position(0).z, 0.5f);
  EXPECT_FLOAT_EQ(particles.get_velocity(0).z, 3.2f);
}

// 5. Collisione con il soffitto (asse Z, quota massima)
TEST_F(BoundarySystemTest, CollisionCeiling) {
  add_particle({0.0f, 0.0f, 20.2f}, {0.0f, 0.0f, 3.0f});

  boundary.resolve(particles, config);

  EXPECT_FLOAT_EQ(particles.get_position(0).z, 19.5f);
  EXPECT_FLOAT_EQ(particles.get_velocity(0).z, -2.4f);
}

// 6. Collisione con la parete Y negativa
TEST_F(BoundarySystemTest, CollisionNegativeY) {
  add_particle({0.0f, -10.2f, 10.0f}, {0.0f, -4.0f, 0.0f});

  boundary.resolve(particles, config);

  EXPECT_FLOAT_EQ(particles.get_position(0).y, -9.5f);
  EXPECT_FLOAT_EQ(particles.get_velocity(0).y, 3.2f);
}

// 7. Collisione con la parete Y positiva
TEST_F(BoundarySystemTest, CollisionPositiveY) {
  add_particle({0.0f, 10.2f, 10.0f}, {0.0f, 4.0f, 0.0f});

  boundary.resolve(particles, config);

  EXPECT_FLOAT_EQ(particles.get_position(0).y, 9.5f);
  EXPECT_FLOAT_EQ(particles.get_velocity(0).y, -3.2f);
}

// 8. Restituzione parziale
TEST_F(BoundarySystemTest, PartialRestitution) {
  config.restitution = 0.5f;

  add_particle({0.0f, 0.0f, 0.2f}, {0.0f, 0.0f, -4.0f});

  boundary.resolve(particles, config);

  EXPECT_FLOAT_EQ(particles.get_velocity(0).z, 2.0f);
}

// 9. Restituzione nulla
TEST_F(BoundarySystemTest, ZeroRestitution) {
  config.restitution = 0.0f;

  add_particle({0.0f, 0.0f, 0.2f}, {0.0f, 0.0f, -4.0f});

  boundary.resolve(particles, config);

  EXPECT_FLOAT_EQ(particles.get_velocity(0).z, 0.0f);
}

// 10. Particella fuori dal dominio ma già in rientro
TEST_F(BoundarySystemTest, ParticleAlreadyMovingInside) {
  add_particle({0.0f, 0.0f, 0.2f}, {0.0f, 0.0f, 3.0f});

  boundary.resolve(particles, config);

  EXPECT_FLOAT_EQ(particles.get_position(0).z, 0.5f);
  EXPECT_FLOAT_EQ(particles.get_velocity(0).z, 3.0f);
}

// 11. Collisione simultanea con due pareti
TEST_F(BoundarySystemTest, CornerCollision) {
  add_particle({10.2f, 0.0f, 20.2f}, {2.0f, 0.0f, 3.0f});

  boundary.resolve(particles, config);

  const auto position = particles.get_position(0);
  const auto velocity = particles.get_velocity(0);

  EXPECT_FLOAT_EQ(position.x, 9.5f);
  EXPECT_FLOAT_EQ(position.z, 19.5f);

  EXPECT_FLOAT_EQ(velocity.x, -1.6f);
  EXPECT_FLOAT_EQ(velocity.z, -2.4f);
}
} // namespace core
