#include <core/particle.hpp>
#include <core/particle_system.hpp>
#include <glm/ext/vector_float3.hpp>
#include <gtest/gtest.h>
#include <physics/impulse.hpp>
#include <vector>

namespace {

void expect_vec3_near(const glm::vec3 &actual, const glm::vec3 &expected,
                      float tolerance = 1e-5f) {
  EXPECT_NEAR(actual.x, expected.x, tolerance);
  EXPECT_NEAR(actual.y, expected.y, tolerance);
  EXPECT_NEAR(actual.z, expected.z, tolerance);
}

core::Particle make_particle(glm::vec3 velocity, float mass = 1.0f) {
  return {glm::vec3{0.0f}, velocity, mass, 0.5f};
}

phy::Contact make_contact(std::size_t first, std::size_t second,
                          glm::vec3 normal) {
  return {first, second, normal, 0.0f};
}

} // namespace

class ImpulseSolverTest : public ::testing::Test {
protected:
  core::ParticleSystem particles;
  phy::impulseSolver solver;
};

TEST_F(ImpulseSolverTest, ElasticCollisionEqualMasses) {
  particles.add(make_particle({2.0f, 0.0f, 0.0f}));
  particles.add(make_particle({0.0f, 0.0f, 0.0f}));

  std::vector<phy::Contact> contacts{make_contact(0, 1, {1.0f, 0.0f, 0.0f})};

  solver.resolve_velocity(particles, contacts, 1.0f);
  solver.resolve_position(particles, contacts);

  expect_vec3_near(particles.get_velocity(0), {0.0f, 0.0f, 0.0f});
  expect_vec3_near(particles.get_velocity(1), {2.0f, 0.0f, 0.0f});
}

TEST_F(ImpulseSolverTest, InelasticCollision) {
  particles.add(make_particle({2.0f, 0.0f, 0.0f}));
  particles.add(make_particle({0.0f, 0.0f, 0.0f}));

  std::vector<phy::Contact> contacts{make_contact(0, 1, {1.0f, 0.0f, 0.0f})};

  solver.resolve_velocity(particles, contacts, 0.0f);
  solver.resolve_position(particles, contacts);

  expect_vec3_near(particles.get_velocity(0), {1.0f, 0.0f, 0.0f});
  expect_vec3_near(particles.get_velocity(1), {1.0f, 0.0f, 0.0f});
}

TEST_F(ImpulseSolverTest, DifferentMasses) {
  particles.add(make_particle({2.0f, 0.0f, 0.0f}, 2.0f));
  particles.add(make_particle({0.0f, 0.0f, 0.0f}, 1.0f));

  std::vector<phy::Contact> contacts{make_contact(0, 1, {1.0f, 0.0f, 0.0f})};

  solver.resolve_velocity(particles, contacts, 1.0f);
  solver.resolve_position(particles, contacts);

  expect_vec3_near(particles.get_velocity(0), {2.0f / 3.0f, 0.0f, 0.0f});
  expect_vec3_near(particles.get_velocity(1), {8.0f / 3.0f, 0.0f, 0.0f});

  const float initial_momentum = 2.0f * 2.0f;
  const float final_momentum =
      2.0f * particles.get_velocity(0).x + particles.get_velocity(1).x;

  EXPECT_NEAR(final_momentum, initial_momentum, 1e-5f);
}

TEST_F(ImpulseSolverTest, SeparatingParticles) {
  particles.add(make_particle({0.0f, 0.0f, 0.0f}));
  particles.add(make_particle({1.0f, 0.0f, 0.0f}));

  std::vector<phy::Contact> contacts{make_contact(0, 1, {1.0f, 0.0f, 0.0f})};

  solver.resolve_velocity(particles, contacts, 1.0f);
  solver.resolve_position(particles, contacts);

  expect_vec3_near(particles.get_velocity(0), {0.0f, 0.0f, 0.0f});
  expect_vec3_near(particles.get_velocity(1), {1.0f, 0.0f, 0.0f});
}

TEST_F(ImpulseSolverTest, TangentialVelocity) {
  particles.add(make_particle({0.0f, 2.0f, 0.0f}));
  particles.add(make_particle({0.0f, 0.0f, 0.0f}));

  std::vector<phy::Contact> contacts{make_contact(0, 1, {1.0f, 0.0f, 0.0f})};

  solver.resolve_velocity(particles, contacts, 1.0f);
  solver.resolve_position(particles, contacts);

  expect_vec3_near(particles.get_velocity(0), {0.0f, 2.0f, 0.0f});
  expect_vec3_near(particles.get_velocity(1), {0.0f, 0.0f, 0.0f});
}

TEST_F(ImpulseSolverTest, EmptyContacts) {
  particles.add(make_particle({2.0f, 0.0f, 0.0f}));
  particles.add(make_particle({0.0f, 0.0f, 0.0f}));

  const auto initial_a = particles.get_velocity(0);
  const auto initial_b = particles.get_velocity(1);

  const std::vector<phy::Contact> contacts{};

  solver.resolve_velocity(particles, contacts, 1.0f);
  solver.resolve_position(particles, contacts);

  expect_vec3_near(particles.get_velocity(0), initial_a);
  expect_vec3_near(particles.get_velocity(1), initial_b);
}

TEST_F(ImpulseSolverTest, MultipleContacts) {
  particles.add(make_particle({2.0f, 0.0f, 0.0f}));
  particles.add(make_particle({0.0f, 0.0f, 0.0f}));

  particles.add(make_particle({0.0f, 0.0f, 0.0f}));
  particles.add(make_particle({-4.0f, 0.0f, 0.0f}));

  std::vector<phy::Contact> contacts{make_contact(0, 1, {1.0f, 0.0f, 0.0f}),
                                     make_contact(2, 3, {1.0f, 0.0f, 0.0f})};

  solver.resolve_velocity(particles, contacts, 1.0f);
  solver.resolve_position(particles, contacts);

  expect_vec3_near(particles.get_velocity(0), {0.0f, 0.0f, 0.0f});
  expect_vec3_near(particles.get_velocity(1), {2.0f, 0.0f, 0.0f});

  expect_vec3_near(particles.get_velocity(2), {-4.0f, 0.0f, 0.0f});
  expect_vec3_near(particles.get_velocity(3), {0.0f, 0.0f, 0.0f});
}
