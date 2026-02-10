#include "raylib.h"
#include <math.h>

typedef struct {
  Vector2 position;
  Vector2 velocity;
  Vector2 acceleration;
  float mass;
  Color color;
} Planet;

Vector2 addVectors(Vector2 a, Vector2 b) {
  Vector2 result = {a.x + b.x, a.y + b.y};
  return result;
}

Vector2 scaleVector(Vector2 v, float scalar) {
  Vector2 result = {v.x * scalar, v.y * scalar};
  return result;
}

float getDistance(Vector2 a, Vector2 b) {
  float dx = b.x - a.x;
  float dy = b.y - a.y;
  return sqrtf(dx * dx + dy * dy);
}

Vector2 getDirection(Vector2 from, Vector2 to) {
  float distance = getDistance(from, to);
  if (distance == 0)
    return (Vector2){0, 0}; // Avoid division by zero
  Vector2 direction = {(to.x - from.x) / distance, (to.y - from.y) / distance};
  return direction;
}

Vector2 getGravitationalForce(Planet p1, Planet p2) {
  // const float G = 6.67430e-11f; // Gravitational constant
  const float G =
      1000.0f; // Scaled gravitational constant for better visualization
  float distance = getDistance(p1.position, p2.position);
  if (distance == 0)
    return (Vector2){0, 0}; // Avoid division by zero

  float magnitude = G * (p1.mass * p2.mass) / (distance * distance);
  Vector2 direction = getDirection(p1.position, p2.position);
  Vector2 force = scaleVector(direction, magnitude);
  return force;
}

Planet updatePlanet(Planet planet, float dt) {
  planet.velocity =
      addVectors(planet.velocity, scaleVector(planet.acceleration, dt));
  planet.position =
      addVectors(planet.position, scaleVector(planet.velocity, dt));
  return planet;
}

int main(void) {
  const int screenWidth = 800;
  const int screenHeight = 450;

  InitWindow(screenWidth, screenHeight, "basic window");

  SetTargetFPS(60);

  Planet planet1 = {
      {(float)GetScreenWidth() / 3.0f, (float)GetScreenHeight() / 2.0f},
      {0.0f, 0.0f},
      {0.0f, 0.0f},
      42.0f,
      RED,
  };

  Planet planet2 = {
      {(float)GetScreenWidth() * 2.0f / 3.0f, (float)GetScreenHeight() / 2.0f},
      {0.0f, -10.0f},
      {0.0f, 0.0f},
      10.0f,
      BLUE,
  };

  // Main game loop
  while (!WindowShouldClose()) {
    float dt = GetFrameTime();

    Vector2 force = getGravitationalForce(planet1, planet2);
    planet1.acceleration = scaleVector(force, 1.0f / planet1.mass);
    planet2.acceleration = scaleVector(force, -1.0f / planet2.mass);

    planet1 = updatePlanet(planet1, dt);
    planet2 = updatePlanet(planet2, dt);

    BeginDrawing();
    {
      ClearBackground(RAYWHITE);

      DrawCircleV(planet1.position, planet1.mass, planet1.color);
      DrawCircleV(planet2.position, planet2.mass, planet2.color);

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
