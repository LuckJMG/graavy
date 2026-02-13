#include "math.h"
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

void DrawSpaceMech(float size, Vector2 offset, Color color) {
  float width = (float)GetScreenWidth();
  float height = (float)GetScreenHeight();

  // Draw vertical lines
  for (float x = 0; x <= width - offset.x; x += size)
    DrawLineV((Vector2){x + offset.x, 0}, (Vector2){x + offset.x, height},
              color);

  // Draw horizontal lines
  for (float y = 0; y <= height - offset.y; y += size)
    DrawLineV((Vector2){0, y + offset.y}, (Vector2){width, y + offset.y},
              color);
}

Camera2D HandleCamera(Camera2D camera) {
  // Keyboard Movement
  if (IsKeyDown(KEY_W))
    camera.target.y -= 5.0f / camera.zoom;
  if (IsKeyDown(KEY_S))
    camera.target.y += 5.0f / camera.zoom;
  if (IsKeyDown(KEY_A))
    camera.target.x -= 5.0f / camera.zoom;
  if (IsKeyDown(KEY_D))
    camera.target.x += 5.0f / camera.zoom;
  // Mouse Movement
  else if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
    Vector2 delta = GetMouseDelta();
    delta = Vector2Scale(delta, -1.0f / camera.zoom);
    camera.target = Vector2Add(camera.target, delta);
  }

  // Keyboard Zoom
  if (IsKeyDown(KEY_MINUS) || IsKeyDown(KEY_EQUAL)) {
    Vector2 screenCenter =
        (Vector2){(float)GetScreenWidth() / 2, (float)GetScreenHeight() / 2};

    Vector2 cameraCenter = GetScreenToWorld2D(screenCenter, camera);
    camera.offset = screenCenter;
    camera.target = cameraCenter;

    float zoomSpeed = 0.02f * camera.zoom;
    if (IsKeyDown(KEY_MINUS))
      camera.zoom = expf(logf(camera.zoom) - zoomSpeed);
    else
      camera.zoom = expf(logf(camera.zoom) + zoomSpeed);
  }
  // Mouse Zoom
  else if (GetMouseWheelMove() != 0) {
    Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), camera);
    camera.offset = GetMousePosition();
    camera.target = mouseWorldPos;

    float scale = 0.2f * GetMouseWheelMove();
    camera.zoom = expf(logf(camera.zoom) + scale);
  }

  camera.zoom = Clamp(camera.zoom, 0.125f, 64.0f);
  return camera;
}

int main(void) {
  const int screenWidth = 720;
  const int screenHeight = 480;
  InitWindow(screenWidth, screenHeight,
             "Graavy - The groovy gravity simulation");

  const int length = 3;
  Planet planets[] = {
      {
          {screenPosition('x', 2, 1), screenPosition('y', 2, 1)},
          {0.0f, 0.0f},
          {0.0f, 0.0f},
          100.0f,
          RED,
      },
      {
          {screenPosition('x', 4, 1), screenPosition('y', 2, 1)},
          {0.0f, 25.0f},
          {0.0f, 0.0f},
          10.0f,
          BLUE,
      },
      {
          {screenPosition('x', 4, 3), screenPosition('y', 2, 1)},
          {0.0f, -25.0f},
          {0.0f, 0.0f},
          5.0f,
          GREEN,
      }};

  Camera2D camera = {0};
  camera.target = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f};
  camera.offset = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f};
  camera.rotation = 0.0f;
  camera.zoom = 1.0f;

  SetTargetFPS(60);

  // Main game loop
  while (!WindowShouldClose()) {
    camera = HandleCamera(camera);

    float dt = GetFrameTime();

    for (int i = 0; i < length; i++)
      planets[i].acceleration = (Vector2){0, 0};

    for (int i = 0; i < length; i++) {
      for (int j = i + 1; j < length; j++) {
        Vector2 force = getGravitationalForce(planets[i], planets[j]);
        planets[i].acceleration =
            Vector2Add(planets[i].acceleration,
                       Vector2Scale(force, 1.0f / planets[i].mass));
        planets[j].acceleration =
            Vector2Add(planets[j].acceleration,
                       Vector2Scale(force, -1.0f / planets[j].mass));
      }
    }

    for (int i = 0; i < length; i++)
      planets[i] = updatePlanet(planets[i], dt);

    BeginDrawing();
    {
      ClearBackground((Color){27, 27, 27, 255});

      float meshSize = camera.zoom * 100.0f;
      Vector2 worldZero = GetWorldToScreen2D((Vector2){0, 0}, camera);

      DrawSpaceMech(
          meshSize,
          (Vector2){fmod(worldZero.x, meshSize), fmod(worldZero.y, meshSize)},
          GRAY);

      BeginMode2D(camera);
      {
        for (int i = 0; i < length; i++)
          DrawCircleV(planets[i].position, planets[i].mass, planets[i].color);
      }
      EndMode2D();
    }
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
