#include <core/particle.hpp>
#include <core/particle_system.hpp>
#include <core/simulation_config.hpp>
#include <glm/ext/vector_float3.hpp>
#include <gtest/gtest.h>
#include <physics/integrator.hpp>

namespace {

void expect_vec3_near(const glm::vec3 &actual, const glm::vec3 &expected,
                      float tolerance = 1e-5f) {
  EXPECT_NEAR(actual.x, expected.x, tolerance);
  EXPECT_NEAR(actual.y, expected.y, tolerance);
  EXPECT_NEAR(actual.z, expected.z, tolerance);
}

core::Particle make_particle(glm::vec3 position, glm::vec3 velocity) {
  return {position, velocity, 1.0f, 0.5f};
}

} // namespace

class IntegratorTest : public ::testing::Test {
protected:
  core::ParticleSystem particles;
  core::SimulationConfig config;

  void SetUp() override {
    config.delta_t = 0.1f;
    config.gravity = {0.0f, 0.0f, -10.0f};
  }
};

TEST_F(IntegratorTest, UpdatesPositionWithGravity) {
  particles.add(make_particle({0.0f, 0.0f, 10.0f}, {0.0f, 0.0f, 2.0f}));

  phy::Integrator integrator(particles, config);

  integrator.update_position();

  // z = 10 + 2*0.1 - 0.5*10*0.1^2 = 10.15
  expect_vec3_near(particles.get_position(0), {0.0f, 0.0f, 10.15f});
}

TEST_F(IntegratorTest, UpdatesVelocityWithGravity) {
  particles.add(make_particle({0.0f, 0.0f, 10.0f}, {0.0f, 0.0f, 2.0f}));

  phy::Integrator integrator(particles, config);

  integrator.update_velocity();

  // vz = 2 - 10*0.1 = 1
  expect_vec3_near(particles.get_velocity(0), {0.0f, 0.0f, 1.0f});
}

TEST_F(IntegratorTest, UpdatesPositionWithoutGravity) {
  config.gravity = {0.0f, 0.0f, 0.0f};

  particles.add(make_particle({1.0f, 2.0f, 3.0f}, {2.0f, 3.0f, 4.0f}));

  phy::Integrator integrator(particles, config);

  integrator.update_position();

  expect_vec3_near(particles.get_position(0), {1.2f, 2.3f, 3.4f});
}

TEST_F(IntegratorTest, GravityActsAlongNegativeZ) {
  particles.add(make_particle({0.0f, 0.0f, 5.0f}, {0.0f, 0.0f, 0.0f}));

  phy::Integrator integrator(particles, config);

  integrator.update_velocity();

  EXPECT_NEAR(particles.get_velocity(0).x, 0.0f, 1e-5f);
  EXPECT_NEAR(particles.get_velocity(0).y, 0.0f, 1e-5f);
  EXPECT_NEAR(particles.get_velocity(0).z, -1.0f, 1e-5f);
}

TEST_F(IntegratorTest, StationaryParticleStartsFalling) {
  particles.add(make_particle({0.0f, 0.0f, 5.0f}, {0.0f, 0.0f, 0.0f}));

  phy::Integrator integrator(particles, config);

  integrator.update_position();
  integrator.update_velocity();

  expect_vec3_near(particles.get_position(0), {0.0f, 0.0f, 4.95f});

  expect_vec3_near(particles.get_velocity(0), {0.0f, 0.0f, -1.0f});
}

TEST_F(IntegratorTest, EmptyParticleSystem) {
  phy::Integrator integrator(particles, config);

  EXPECT_NO_THROW(integrator.update_position());
  EXPECT_NO_THROW(integrator.update_velocity());

  EXPECT_TRUE(particles.empty());
}
