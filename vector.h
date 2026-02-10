#pragma once

#include "raylib.h"
#include <math.h>

static inline Vector2 addVectors(Vector2 a, Vector2 b) {
  Vector2 result = {a.x + b.x, a.y + b.y};
  return result;
}

static inline Vector2 scaleVector(Vector2 v, float scalar) {
  Vector2 result = {v.x * scalar, v.y * scalar};
  return result;
}

static inline float getDistance(Vector2 a, Vector2 b) {
  float dx = b.x - a.x;
  float dy = b.y - a.y;
  return sqrtf(dx * dx + dy * dy);
}

static inline Vector2 getDirection(Vector2 from, Vector2 to) {
  float distance = getDistance(from, to);
  if (distance == 0)
    return (Vector2){0, 0}; // Avoid division by zero
  Vector2 direction = {(to.x - from.x) / distance, (to.y - from.y) / distance};
  return direction;
}
