#include <core/particle.hpp>
#include <core/particle_system.hpp>
#include <cstddef>
#include <glm/vec3.hpp>
#include <gtest/gtest.h>
#include <physics/narrow_phase.hpp>
#include <vector>

class NarrowPhaseTest : public ::testing::Test {
protected:
  core::ParticleSystem sistema;
  phy::narrowPhase narrow_phase;

  std::vector<phy::particlePair> coppie;
  std::vector<phy::Contact> contatti;

  void add_particle(glm::vec3 position, float radius = 1.0f,
                    float mass = 1.0f) {
    sistema.add({position, glm::vec3{0.0f}, mass, radius});
  }

  void SetUp() override {
    // Stato iniziale vuoto
  }

  void generate_contacts() {
    narrow_phase.generate_contact(sistema, coppie, contatti);
  }
};

// 1. Due sfere separate: nessuna collisione
TEST_F(NarrowPhaseTest, SeparatedParticles) {

  add_particle({0.0f, 0.0f, 0.0f});
  add_particle({3.0f, 0.0f, 0.0f});

  coppie.push_back({0, 1});

  generate_contacts();

  EXPECT_TRUE(contatti.empty());
}

// 2. Due sfere tangenti: collisione con penetrazione zero
TEST_F(NarrowPhaseTest, TangentParticles) {

  add_particle({0.0f, 0.0f, 0.0f});
  add_particle({2.0f, 0.0f, 0.0f});

  coppie.push_back({0, 1});

  generate_contacts();

  ASSERT_EQ(contatti.size(), 1);

  EXPECT_EQ(contatti[0].first, 0);
  EXPECT_EQ(contatti[0].second, 1);

  EXPECT_NEAR(contatti[0].penetration, 0.0f, 1e-6f);

  EXPECT_NEAR(contatti[0].normal.x, 1.0f, 1e-6f);
  EXPECT_NEAR(contatti[0].normal.y, 0.0f, 1e-6f);
  EXPECT_NEAR(contatti[0].normal.z, 0.0f, 1e-6f);
}

// 3. Due sfere sovrapposte
TEST_F(NarrowPhaseTest, OverlappingParticles) {

  add_particle({0.0f, 0.0f, 0.0f});
  add_particle({1.5f, 0.0f, 0.0f});

  coppie.push_back({0, 1});

  generate_contacts();

  ASSERT_EQ(contatti.size(), 1);

  EXPECT_NEAR(contatti[0].penetration, 0.5f, 1e-6f);

  EXPECT_NEAR(contatti[0].normal.x, 1.0f, 1e-6f);
  EXPECT_NEAR(contatti[0].normal.y, 0.0f, 1e-6f);
  EXPECT_NEAR(contatti[0].normal.z, 0.0f, 1e-6f);
}

// 4. Centri coincidenti: normale di fallback
TEST_F(NarrowPhaseTest, CoincidentCenters) {

  add_particle({0.0f, 0.0f, 0.0f});
  add_particle({0.0f, 0.0f, 0.0f});

  coppie.push_back({0, 1});

  generate_contacts();

  ASSERT_EQ(contatti.size(), 1);

  EXPECT_NEAR(contatti[0].penetration, 2.0f, 1e-6f);

  EXPECT_NEAR(contatti[0].normal.x, 1.0f, 1e-6f);
  EXPECT_NEAR(contatti[0].normal.y, 0.0f, 1e-6f);
  EXPECT_NEAR(contatti[0].normal.z, 0.0f, 1e-6f);
}

// 5. Raggi differenti
TEST_F(NarrowPhaseTest, DifferentRadii) {

  add_particle({0.0f, 0.0f, 0.0f}, 2.0f);
  add_particle({2.5f, 0.0f, 0.0f}, 1.0f);

  coppie.push_back({0, 1});

  generate_contacts();

  ASSERT_EQ(contatti.size(), 1);

  EXPECT_NEAR(contatti[0].penetration, 0.5f, 1e-6f);
}

// 6. Più coppie candidate, ma solo alcune collidono
TEST_F(NarrowPhaseTest, MultipleCandidatePairs) {

  add_particle({0.0f, 0.0f, 0.0f});
  add_particle({1.5f, 0.0f, 0.0f});
  add_particle({5.0f, 0.0f, 0.0f});

  coppie.push_back({0, 1});
  coppie.push_back({0, 2});
  coppie.push_back({1, 2});

  generate_contacts();

  ASSERT_EQ(contatti.size(), 1);

  EXPECT_EQ(contatti[0].first, 0);
  EXPECT_EQ(contatti[0].second, 1);

  EXPECT_NEAR(contatti[0].penetration, 0.5f, 1e-6f);
}

// 7. Nessuna coppia candidata
TEST_F(NarrowPhaseTest, EmptyCandidates) {

  add_particle({0.0f, 0.0f, 0.0f});
  add_particle({1.0f, 0.0f, 0.0f});

  generate_contacts();

  EXPECT_TRUE(contatti.empty());
}

// 8. Il buffer deve essere ripulito a ogni chiamata
TEST_F(NarrowPhaseTest, ContactsBufferIsCleared) {

  add_particle({0.0f, 0.0f, 0.0f});
  add_particle({1.5f, 0.0f, 0.0f});

  coppie.push_back({0, 1});

  generate_contacts();

  ASSERT_EQ(contatti.size(), 1);

  // La seconda chiamata non deve duplicare i contatti
  generate_contacts();

  EXPECT_EQ(contatti.size(), 1);
}
