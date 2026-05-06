#pragma once

#include <raylib.h>

#define MAX_PIPES 10

typedef struct {
  float posX;
  bool active;
  bool hasPassed;
  float gapSize;
  float gapY;
} Pipe;

typedef struct {
  Pipe pipes[MAX_PIPES];
  float spawnDelay;
  float spawnTimer;
  int width;
  int speed;

  Texture2D textureCap;
  Texture2D textureBody;
} Pipes;

Pipes InitPipe(Texture2D textureCap, Texture2D textureBody);
void DrawPipe(Pipes *pipes, float groundY);
void UpdatePipe(Pipes *pipes, float groundY);
