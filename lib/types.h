#pragma once
#include "ring.h"
#include <raylib.h>

typedef struct {
  Vector2 position;
  Vector2 velocity;
  Vector2 acceleration;
  float radius;
  float mass;
  Color color;
  Ring trail;
} Planet;

typedef Planet T;
