#include "lib/list.h"
#include "lib/ring.h"
#include "lib/types.h"
#include "math.h"
#include "raylib.h"
#include "raymath.h"

Vector2 getGravitationalForce(const Planet *p1, const Planet *p2) {
  // Scaled gravitational constant for better visualization
  const float G = 1000.0f;

  float distance = Vector2Distance(p1->position, p2->position);

  if (distance == 0)
    return (Vector2){0, 0}; // Avoid division by zero

  float magnitude = G * (p1->mass * p2->mass) / (distance * distance);
  Vector2 direction =
      Vector2Normalize(Vector2Subtract(p2->position, p1->position));
  Vector2 force = Vector2Scale(direction, magnitude);
  return force;
}

void updatePlanet(Planet *planet, float dt) {
  planet->velocity =
      Vector2Add(planet->velocity, Vector2Scale(planet->acceleration, dt));
  planet->position =
      Vector2Add(planet->position, Vector2Scale(planet->velocity, dt));

  const float trailThreshold = 5.0f;
  if (Vector2Distance(RingAt(&planet->trail, -1), planet->position) >
      trailThreshold)
    RingAppend(&planet->trail, planet->position);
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

void DrawArrow(Vector2 start, Vector2 end, float thickness, Color color) {
  float headLength = thickness * 3;
  float headWidth = headLength * 2 / sqrtf(3); // Equilateral triangle

  Vector2 direction = Vector2Normalize(Vector2Subtract(end, start));

  Vector2 tip = Vector2Add(end, Vector2Scale(direction, headLength));
  Vector2 right = Vector2Add(
      end, Vector2Scale(Vector2Rotate(direction, 90 * DEG2RAD), headWidth / 2));
  Vector2 left =
      Vector2Add(end, Vector2Scale(Vector2Rotate(direction, -90 * DEG2RAD),
                                   headWidth / 2));

  DrawLineEx(start, end, thickness, color); // Body
  DrawTriangle(tip, left, right, color);    // Head
}

void DrawVelocity(const Planet *planet) {
  float speed = Vector2Length(planet->velocity);
  Vector2 direction = Vector2Normalize(planet->velocity);

  float radiusOffset = 2.0f + planet->radius;
  float thickness = 0.05f * speed;

  // Arrow
  Vector2 offset = Vector2Scale(direction, radiusOffset);
  Vector2 start = Vector2Add(planet->position, offset);
  Vector2 end = Vector2Add(start, planet->velocity);
  DrawArrow(start, end, thickness, planet->color);

  // Text
  const char *speedText = TextFormat("Speed: %.2f", speed);
  DrawText(speedText, planet->position.x + radiusOffset + 10.0f,
           planet->position.y - 4.0f, 10, planet->color);
}

void DrawTrail(const Planet *planet, Color color, float thickness) {
  for (int i = 0; i < RingLength(&planet->trail) - 1; i++) {
    if (Vector2Distance(planet->position, RingAt(&planet->trail, i)) <
        planet->radius)
      continue;

    float alpha = (float)i / RingLength(&planet->trail);
    DrawSplineSegmentLinear(RingAt(&planet->trail, i),
                            RingAt(&planet->trail, i + 1), thickness,
                            (Color){color.r, color.g, color.b, alpha * 255});
  }
}

Camera2D HandleCamera(Camera2D camera) {
  // Mouse Movement
  if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
    Vector2 delta = GetMouseDelta();
    delta = Vector2Scale(delta, -1.0f / camera.zoom);
    camera.target = Vector2Add(camera.target, delta);
  }
  // Keyboard Movement
  else {
    if (IsKeyDown(KEY_W))
      camera.target.y -= 5.0f / camera.zoom;
    else if (IsKeyDown(KEY_S))
      camera.target.y += 5.0f / camera.zoom;

    if (IsKeyDown(KEY_A))
      camera.target.x -= 5.0f / camera.zoom;
    else if (IsKeyDown(KEY_D))
      camera.target.x += 5.0f / camera.zoom;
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

  const int trailLength = 100;
  const int length = 3;
  List planets =
      ListFromArray((Planet[]){{
                                   .position = {screenPosition('x', 2, 1),
                                                screenPosition('y', 2, 1)},
                                   .velocity = {0.0f, 0.0f},
                                   .acceleration = {0.0f, 0.0f},
                                   .radius = 100.0f,
                                   .mass = 100.0f,
                                   .color = RED,
                                   .trail = RingNew(trailLength),
                               },
                               {
                                   .position = {screenPosition('x', 4, 1),
                                                screenPosition('y', 2, 1)},
                                   .velocity = {0.0f, 25.0f},
                                   .acceleration = {0.0f, 0.0f},
                                   .radius = 10.0f,
                                   .mass = 10.0f,
                                   .color = BLUE,
                                   .trail = RingNew(trailLength),
                               },
                               {
                                   .position = {screenPosition('x', 4, 3),
                                                screenPosition('y', 2, 1)},
                                   .velocity = {0.0f, -25.0f},
                                   .acceleration = {0.0f, 0.0f},
                                   .radius = 5.0f,
                                   .mass = 5.0f,
                                   .color = GREEN,
                                   .trail = RingNew(trailLength),
                               }},
                    3);

  for (int i = 0; i < ListLength(&planets); i++)
    RingAppend(&ListGet(&planets, i)->trail, ListGet(&planets, i)->position);

  Camera2D camera = {
      .target = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f},
      .offset = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f},
      .rotation = 0.0f,
      .zoom = 1.0f,
  };

  SetTargetFPS(60);

  // Main game loop
  while (!WindowShouldClose()) {
    camera = HandleCamera(camera);

    float dt = GetFrameTime();

    for (int i = 0; i < ListLength(&planets); i++)
      planets.data[i].acceleration = (Vector2){0, 0};

    for (int i = 0; i < length; i++) {
      for (int j = i + 1; j < length; j++) {
        Vector2 force =
            getGravitationalForce(ListGet(&planets, i), ListGet(&planets, j));
        ListGet(&planets, i)->acceleration =
            Vector2Add(ListAt(&planets, i).acceleration,
                       Vector2Scale(force, 1.0f / ListAt(&planets, i).mass));
        ListGet(&planets, j)->acceleration =
            Vector2Add(ListAt(&planets, j).acceleration,
                       Vector2Scale(force, -1.0f / ListAt(&planets, j).mass));
      }
    }

    for (int i = 0; i < ListLength(&planets); i++)
      updatePlanet(ListGet(&planets, i), dt);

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
        for (int i = 0; i < length; i++) {
          DrawCircleV(ListAt(&planets, i).position, ListAt(&planets, i).mass,
                      ListAt(&planets, i).color);
          DrawVelocity(ListGet(&planets, i));
          DrawTrail(ListGet(&planets, i), ListAt(&planets, i).color,
                    2.0f / camera.zoom);
        }
      }
      EndMode2D();
    }
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
