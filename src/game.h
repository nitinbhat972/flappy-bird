#pragma once

#include "bird.h"
#include "ground.h"
#include "pipe.h"

#include <stdbool.h>

typedef enum {
  STATE_PLAYING,
  STATE_PAUSED,
  STATE_GAMEOVER,
  STATE_MENU,
} GameState;

typedef struct {
  GameState state;
  Bird bird;
  Pipes pipe;
  Ground ground;
  int score;
  int bestScore;

  Texture2D background;
  float bgX;
  float bgSpeed;

  Texture2D birdTexture;
  Texture2D groundTexture;
  Texture2D pipeCapTexture;
  Texture2D pipeBodyTexture;

  Sound flapSfx;
  Sound hitSfx;
  Sound scoreSfx;
  Music bgm;
} Game;

Game InitGame();
void LoadGame(Game *game);
void UpdateGame(Game *game);
void DrawGame(Game *game);
void CloseGame(Game *game);
