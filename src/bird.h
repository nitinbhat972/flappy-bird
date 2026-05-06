#pragma once

#include <raylib.h>

typedef struct {
  Vector2 pos;
  float velY;
  Vector2 size;

  float rotation;
  float rotationFactor;

  Texture2D texture;

  int currentFrame;
  int maxFrame;

  float frameTime;
  float frameTimer;
  float frameWidth;
  float frameHeight;

  Sound flapSfx;
} Bird;

Bird InitBird(Texture2D birdTexture, Sound flapSfx);
void DrawBird(Bird *player);
void UpdateBird(Bird *player);
