#include "raylib.h"
#include "vector.h"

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
  const int screenWidth = 720;
  const int screenHeight = 480;

  InitWindow(screenWidth, screenHeight, "basic window");

  SetTargetFPS(60);

  Planet planet1 = {
      {(float)GetScreenWidth() / 4.0f, (float)GetScreenHeight() / 4.0f},
      {0.0f, 0.0f},
      {0.0f, 0.0f},
      42.0f,
      RED,
  };

  Planet planet2 = {
      {(float)GetScreenWidth() * 3.0f / 4.0f, (float)GetScreenHeight() / 4.0f},
      {-5.0f, 0.0f},
      {0.0f, 0.0f},
      10.0f,
      BLUE,
  };

  Planet planet3 = {
      {(float)GetScreenWidth() * 2.0f / 4.0f,
       (float)GetScreenHeight() * 3.0f / 4.0f},
      {5.0f, 0.0f},
      {0.0f, 0.0f},
      20.0f,
      GREEN,
  };

  // Main game loop
  while (!WindowShouldClose()) {
    float dt = GetFrameTime();

    Vector2 force = getGravitationalForce(planet1, planet2);
    planet1.acceleration = scaleVector(force, 1.0f / planet1.mass);
    planet2.acceleration = scaleVector(force, -1.0f / planet2.mass);

    force = getGravitationalForce(planet1, planet3);
    planet1.acceleration = addVectors(planet1.acceleration,
                                      scaleVector(force, 1.0f / planet1.mass));
    planet3.acceleration = scaleVector(force, -1.0f / planet3.mass);

    force = getGravitationalForce(planet2, planet3);
    planet2.acceleration = addVectors(planet2.acceleration,
                                      scaleVector(force, 1.0f / planet3.mass));
    planet3.acceleration = addVectors(planet3.acceleration,
                                      scaleVector(force, -1.0f / planet2.mass));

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
