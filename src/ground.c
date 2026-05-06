#include "ground.h"
#include <raylib.h>

Ground InitGround(Texture2D groundTexture) {
  Ground ground;
  float height = (float)GetScreenHeight() / 2 - (float)GetScreenHeight() / 4;
  ground.speed = 155.0f;
  ground.texture = groundTexture;
  ground.size = (Vector2){ground.texture.width, height};
  ground.pos = (Vector2){0, GetScreenHeight() - height};
  return ground;
}

void UpdateGround(Ground *ground) {
  float dt = GetFrameTime();
  ground->pos.x -= ground->speed * dt;
  if (ground->pos.x <= -ground->size.x)
    ground->pos.x = 0;
}

void DrawGround(Ground *ground) {
  int splits = GetScreenWidth() / ground->size.x + 2;
  Rectangle src = {0, 0, ground->texture.width, ground->texture.height};
  for (int i = 0; i < splits; i++) {
    Rectangle dest = {ground->pos.x + ground->size.x * i, ground->pos.y,
                      ground->size.x, ground->size.y};
    DrawTexturePro(ground->texture, src, dest, (Vector2){0, 0}, 0.0f, WHITE);
  }
}
