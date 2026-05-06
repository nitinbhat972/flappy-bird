#include "game.h"

#include <raylib.h>
#include <raymath.h>

static bool CheckCollision(Bird *bird, Pipes *pipes, Vector2 birdCenter,
                           float birdRadius) {
  int height = GetScreenHeight();

  Rectangle birdRect =
      (Rectangle){bird->pos.x, bird->pos.y, bird->size.x, bird->size.y};

  for (int i = 0; i < MAX_PIPES; i++) {
    if (pipes->pipes[i].active) {
      Rectangle topPipeRect =
          (Rectangle){pipes->pipes[i].posX, 0, pipes->width,
                      pipes->pipes[i].gapY - pipes->pipes[i].gapSize / 2};
      if (CheckCollisionCircleRec(birdCenter, birdRadius, topPipeRect)) {
        return true;
      }

      Rectangle bottomPipeRect = (Rectangle){
          pipes->pipes[i].posX,
          pipes->pipes[i].gapY + pipes->pipes[i].gapSize / 2, pipes->width,
          height - (pipes->pipes[i].gapY + pipes->pipes[i].gapSize / 2)};
      if (CheckCollisionCircleRec(birdCenter, birdRadius, bottomPipeRect)) {
        return true;
      }
    }
  }
  return false;
}

Game InitGame() {
  Game game = {0};
  game.state = STATE_PLAYING;
  game.score = 0;
  game.bestScore = 0;
  game.bgX = 0.0f;
  game.bgSpeed = 30.0f;
  return game;
}

void LoadGame(Game *game) {
  game->background = LoadTexture("assets/textures/background.png");
  game->bgm = LoadMusicStream("assets/audio/bgm.mp3");
  PlayMusicStream(game->bgm);
  SetMusicVolume(game->bgm, 0.12f);

  game->hitSfx = LoadSound("assets/audio/hit.wav");
  SetSoundVolume(game->hitSfx, 0.4f);

  game->scoreSfx = LoadSound("assets/audio/score.wav");
  SetSoundVolume(game->scoreSfx, 0.4f);

  game->birdTexture = LoadTexture("assets/textures/bird.png");
  game->flapSfx = LoadSound("assets/audio/flap.wav");
  game->bird = InitBird(game->birdTexture, game->flapSfx);
  SetSoundVolume(game->flapSfx, 1.1f);

  game->pipeCapTexture = LoadTexture("assets/textures/pipeCap.png");
  game->pipeBodyTexture = LoadTexture("assets/textures/pipeBody.png");
  game->pipe = InitPipe(game->pipeCapTexture, game->pipeBodyTexture);

  game->groundTexture = LoadTexture("assets/textures/ground.png");
  game->ground = InitGround(game->groundTexture);
}

void UpdateGame(Game *game) {
  int height = GetScreenHeight();
  int width = GetScreenWidth();
  float dt = GetFrameTime();

  UpdateMusicStream(game->bgm);

  switch (game->state) {
  case STATE_PLAYING:
    UpdateBird(&game->bird);
    UpdatePipe(&game->pipe, game->ground.pos.y);
    UpdateGround(&game->ground);

    Vector2 birdCenter = (Vector2){game->bird.pos.x + game->bird.size.x / 2,
                                   game->bird.pos.y + game->bird.size.y / 2};
    float birdRadius = game->bird.size.x * 0.3f;

    if (CheckCollision(&game->bird, &game->pipe, birdCenter, birdRadius) ||
        birdCenter.y + birdRadius >= game->ground.pos.y) {
      game->state = STATE_GAMEOVER;
      PlaySound(game->hitSfx);
    }

    for (int i = 0; i < MAX_PIPES; i++) {
      if (game->pipe.pipes[i].active && !game->pipe.pipes[i].hasPassed &&
          game->bird.pos.x + game->bird.size.x / 2 >
              game->pipe.pipes[i].posX + (float)game->pipe.width / 2) {
        game->pipe.pipes[i].hasPassed = true;
        game->score++;
        PlaySound(game->scoreSfx);
      }
    }

    game->bgX -= game->bgSpeed * dt;

    if (game->bgX <= -width) {
      game->bgX = 0;
    }

    if (IsKeyPressed(KEY_P))
      game->state = STATE_PAUSED;
    else if (IsKeyPressed(KEY_ESCAPE))
      game->state = STATE_MENU;
    break;

  case STATE_GAMEOVER:
    if (game->score > game->bestScore)
      game->bestScore = game->score;

    if (IsKeyPressed(KEY_R)) {
      game->state = STATE_PLAYING;
      game->bird = InitBird(game->birdTexture, game->flapSfx);
      game->pipe = InitPipe(game->pipeCapTexture, game->pipeBodyTexture);
      game->ground = InitGround(game->groundTexture);
      game->score = 0;
    }
    break;

  case STATE_PAUSED:
    if (IsKeyPressed(KEY_P))
      game->state = STATE_PLAYING;
    break;

  case STATE_MENU:
    if (IsKeyPressed(KEY_ESCAPE))
      game->state = STATE_PLAYING;
    break;
  }
}

void DrawGame(Game *game) {
  int height = GetScreenHeight();
  int width = GetScreenWidth();

  DrawTexturePro(
      game->background,
      (Rectangle){0, 0, game->background.width, game->background.height},
      (Rectangle){game->bgX, 0, width, game->ground.pos.y}, (Vector2){0, 0},
      0.0f, WHITE);
  DrawTexturePro(
      game->background,
      (Rectangle){0, 0, game->background.width, game->background.height},
      (Rectangle){game->bgX + width, 0, width, game->ground.pos.y},
      (Vector2){0, 0}, 0.0f, WHITE);

  DrawBird(&game->bird);
  DrawPipe(&game->pipe, game->ground.pos.y);
  DrawGround(&game->ground);

  switch (game->state) {
  case STATE_PLAYING:
    DrawText(TextFormat("Score: %d", game->score), width / 2 - 70, 40, 50,
             YELLOW);
    break;

  case STATE_GAMEOVER:
    DrawRectangle(0, 0, width, height, Fade(BLACK, 0.78));

    DrawText("GAME OVER", width / 2 - 110, height / 2, 40, RED);
    DrawText(TextFormat("Score: %d", game->score), width / 2 - 40,
             height / 2 + 45, 25, YELLOW);

    DrawText(TextFormat("Best: %d", game->bestScore), width / 2 - 15,
             height - 70, 20, PURPLE);
    DrawText("Press r to restart", width / 2 - 100, height - 50, 25, GREEN);
    break;

  case STATE_PAUSED:
    DrawText(TextFormat("Score: %d", game->score), width / 2 - 70, 40, 50,
             YELLOW);
    DrawText("Paused", width / 2 - 50, height / 2, 40, WHITE);
    break;

  case STATE_MENU:
    DrawText("Menu", width / 2 - 50, height / 2 - height / 4, 40, WHITE);
    break;
  }
}

void CloseGame(Game *game) {
  UnloadTexture(game->background);
  UnloadTexture(game->birdTexture);
  UnloadTexture(game->groundTexture);
  UnloadTexture(game->pipeCapTexture);
  UnloadTexture(game->pipeBodyTexture);

  UnloadSound(game->flapSfx);
  UnloadSound(game->hitSfx);
  UnloadSound(game->scoreSfx);
  StopMusicStream(game->bgm);
  UnloadMusicStream(game->bgm);
}
