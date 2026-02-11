#include "raylib.h"
#include "raymath.h"

typedef struct {
  Vector2 position;
  Vector2 velocity;
  Vector2 acceleration;
  float mass;
  Color color;
} Planet;

Vector2 getGravitationalForce(Planet p1, Planet p2) {
  // Scaled gravitational constant for better visualization
  const float G = 1000.0f;

  float distance = Vector2Distance(p1.position, p2.position);

  if (distance == 0)
    return (Vector2){0, 0}; // Avoid division by zero

  float magnitude = G * (p1.mass * p2.mass) / (distance * distance);
  Vector2 direction =
      Vector2Normalize(Vector2Subtract(p2.position, p1.position));
  Vector2 force = Vector2Scale(direction, magnitude);
  return force;
}

Planet updatePlanet(Planet planet, float dt) {
  planet.velocity =
      Vector2Add(planet.velocity, Vector2Scale(planet.acceleration, dt));
  planet.position =
      Vector2Add(planet.position, Vector2Scale(planet.velocity, dt));
  return planet;
}

float screenPosition(char axis, int divisions, int index) {
  float length;
  if (axis == 'x')
    length = (float)GetScreenWidth();
  else
    length = (float)GetScreenHeight();

  return index * length / divisions;
}

int main(void) {
  Planet planet1 = {
      {screenPosition('x', 4, 1), screenPosition('y', 4, 1)},
      {5.0f, -1.0f},
      {0.0f, 0.0f},
      42.0f,
      RED,
  };

  Planet planet2 = {
      {screenPosition('x', 4, 3), screenPosition('y', 4, 1)},
      {-5.0f, 1.0f},
      {0.0f, 0.0f},
      10.0f,
      BLUE,
  };

  Planet planet3 = {
      {screenPosition('x', 4, 2), screenPosition('y', 4, 3)},
      {1.0f, -2.0f},
      {0.0f, 0.0f},
      20.0f,
      GREEN,
  };

  const int screenWidth = 720;
  const int screenHeight = 480;

  InitWindow(screenWidth, screenHeight, "basic window");

  SetTargetFPS(60);

  // Main game loop
  while (!WindowShouldClose()) {
    float dt = GetFrameTime();

    Vector2 force = getGravitationalForce(planet1, planet2);
    planet1.acceleration = Vector2Scale(force, 1.0f / planet1.mass);
    planet2.acceleration = Vector2Scale(force, -1.0f / planet2.mass);

    force = getGravitationalForce(planet1, planet3);
    planet1.acceleration = Vector2Add(planet1.acceleration,
                                      Vector2Scale(force, 1.0f / planet1.mass));
    planet3.acceleration = Vector2Scale(force, -1.0f / planet3.mass);

    force = getGravitationalForce(planet2, planet3);
    planet2.acceleration = Vector2Add(planet2.acceleration,
                                      Vector2Scale(force, 1.0f / planet3.mass));
    planet3.acceleration = Vector2Add(
        planet3.acceleration, Vector2Scale(force, -1.0f / planet2.mass));

    planet1 = updatePlanet(planet1, dt);
    planet2 = updatePlanet(planet2, dt);
    planet3 = updatePlanet(planet3, dt);

    BeginDrawing();
    {
      ClearBackground((Color){27, 27, 27, 255});

      DrawCircleV(planet1.position, planet1.mass, planet1.color);
      DrawCircleV(planet2.position, planet2.mass, planet2.color);
      DrawCircleV(planet3.position, planet3.mass, planet3.color);

      const char *accelStr =
          TextFormat("Acceleration: (%.2f, %.2f)", planet1.acceleration.x,
                     planet1.acceleration.y);
      DrawText(accelStr, 10, 40, 20, DARKGRAY);

      const char *velocityStr = TextFormat(
          "Velocity: (%.0f, %.0f)", planet1.velocity.x, planet1.velocity.y);
      DrawText(velocityStr, 10, 60, 20, DARKGRAY);

      const char *positionStr = TextFormat(
          "Position: (%.0f, %.0f)", planet1.position.x, planet1.position.y);
      DrawText(positionStr, 10, 80, 20, DARKGRAY);
    }
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
