#include "bird.h"

#include <raylib.h>
#include <raymath.h>

static const float GRAVITY = 1000.0f;
static const float JUMP_FORCE = -350.0f;

Bird InitBird(Texture2D birdTexture, Sound flapSfx) {
  Bird bird;

  bird.pos =
      (Vector2){(float)GetScreenWidth() / 2, (float)GetScreenHeight() / 2};
  bird.texture = birdTexture;
  bird.velY = 0.0f;
  bird.size = (Vector2){50, 50};
  bird.rotation = 0.0f;
  bird.rotationFactor = 0.1f;
  bird.maxFrame = 4;
  bird.currentFrame = 0;
  bird.frameTime = 0.1f;
  bird.frameTimer = 0.0;
  bird.frameWidth = bird.texture.width / (float)bird.maxFrame;
  bird.frameHeight = bird.texture.height;
  bird.flapSfx = flapSfx;
  SetSoundVolume(bird.flapSfx, 0.7f);

  return bird;
}

void DrawBird(Bird *bird) {
  Rectangle src = {bird->currentFrame * bird->frameWidth, 0, bird->frameWidth,
                   bird->frameHeight};
  Rectangle dest = {bird->pos.x + bird->size.x / 2,
                    bird->pos.y + bird->size.y / 2, bird->size.x, bird->size.y};
  Vector2 origin = {bird->size.x / 2, bird->size.y / 2};
  DrawTexturePro(bird->texture, src, dest, origin, bird->rotation, WHITE);
}

void UpdateBird(Bird *bird) {
  float dt = GetFrameTime();

  if (IsKeyPressed(KEY_SPACE)) {
    bird->velY = JUMP_FORCE;
    bird->rotation = -45.0f;
    bird->frameTimer = 0.0f;
    PlaySound(bird->flapSfx);
  }

  bird->velY += GRAVITY * dt;
  bird->pos.y += bird->velY * dt;

  float targetRotation = bird->velY * bird->rotationFactor;
  targetRotation = Clamp(targetRotation, -45.0f, 60.0f);

  if (bird->velY <= 0) {
    bird->frameTimer += dt;

    if (bird->frameTimer >= bird->frameTime) {
      bird->currentFrame++;

      if (bird->currentFrame >= bird->maxFrame)
        bird->currentFrame = 0;

      bird->frameTimer -= bird->frameTime;
    }
  } else {
    bird->currentFrame = bird->maxFrame - 1;
    bird->rotation = Lerp(bird->rotation, targetRotation, 20.0f * dt);
  }

  if (bird->pos.y < 0) {
    bird->pos.y = 0;
    bird->velY = 0;
  }
}
