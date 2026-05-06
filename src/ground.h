#pragma once

#include <raylib.h>

typedef struct {
  Vector2 pos;
  float speed;
  Vector2 size;

  Texture2D texture;
} Ground;

Ground InitGround(Texture2D groundTexture);
void UpdateGround(Ground *ground);
void DrawGround(Ground *ground);
