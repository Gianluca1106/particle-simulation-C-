#include "core/particle.hpp"
#include "core/particle_system.hpp"
#include "core/simulation_config.hpp"
#include "physics/boundary_system.hpp"
#include <cstddef>
#include <glm/ext/vector_float3.hpp>
#include <glm/glm.hpp>
#include <physics/integrator.hpp>
#include <raylib.h>

int main() {

  constexpr int SCREEN_WIDTH{1280};
  constexpr int SCREEN_HEIGHT{720};

  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Simulazione 3D particelle");
  // SetTargetFPS(60);

  // camera
  Camera3D camera{};
  camera.position = {25.0f, 0.0f, 28.0f};
  camera.target = {0.0f, 0.0f, 6.0f};
  camera.up = {0.0f, 0.0f, 1.0f};
  camera.fovy = 45.0f;
  camera.projection = CAMERA_PERSPECTIVE;

  DisableCursor();

  // fisica
  core::SimulationConfig config{};

  core::ParticleSystem particles{};
  particles.reserve(100);

  particles.add(core::Particle{.position = {0.0f, 0.0f, 30.0f},
                               .velocity = {0.0f, 0.0f, 0.0f},
                               .mass = 1.0f,
                               .radius = 0.5f});

  phy::Integrator integrator{particles, config};
  phy::BoundarySystem boundary{};

  float accumulator{0.0f};

  while (!WindowShouldClose()) {

    const float frame_dt{GetFrameTime()};
    accumulator += frame_dt;

    while (accumulator >= config.delta_t) {
      integrator.update_position();
      integrator.update_velocity();

      boundary.resolve(particles, config);
      accumulator -= config.delta_t;
    }

    // update
    BeginDrawing();

    // grid posizionata in orizzontale e scritta a mano
    ClearBackground(BLACK);
    BeginMode3D(camera);
    for (int i{-10}; i <= 10; ++i) {
      const float f{static_cast<float>(i)};
      DrawLine3D({f, -10.0f, 0.0f}, {f, 10.0f, 0.0f}, LIGHTGRAY);
      DrawLine3D({-10.0f, f, 0.0f}, {10.0f, f, 0.0f}, LIGHTGRAY);
    }
    for (std::size_t i{}; i < particles.size(); ++i) {
      const glm::vec3 p{particles.get_position(i)};
      const float radius{particles.get_radius(i)};

      DrawSphere({p.x, p.y, p.z}, radius, RED);
    }
    DrawCubeWires({0.0f, 0.0f, 10.0f}, 20.0f, 20.0f, 20.0f, DARKGRAY);
    EndMode3D();

    DrawText("Particle Simulation Engine", 20, 20, 20, BLACK);
    DrawFPS(20, 50);

    EndDrawing();
  }

  EnableCursor();
  CloseWindow();

  return 0;
}
