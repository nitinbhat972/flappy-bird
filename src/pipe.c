#include "pipe.h"
#include <raylib.h>
#include <stdbool.h>

Pipes InitPipe(Texture2D textureCap, Texture2D textureBody) {
  Pipes p;
  for (int i = 0; i < MAX_PIPES; i++) {
    p.pipes[i].hasPassed = false;
    p.pipes[i].active = false;
    p.pipes[i].posX = 0;
    p.pipes[i].gapSize = 200;
    p.pipes[i].gapY = 0;
  }
  p.width = 100;
  p.speed = 150;
  p.spawnDelay = 2.0f;
  p.spawnTimer = p.spawnDelay;
  p.textureCap = textureCap;
  p.textureBody = textureBody;
  return p;
}

void DrawPipe(Pipes *p, float groundY) {
  Rectangle srcCap = {0, 0, p->textureCap.width, p->textureCap.height};
  Rectangle srcCapFlipped = {0, 0, p->textureCap.width, -p->textureCap.height};
  float capH = p->textureCap.height;

  for (int i = 0; i < MAX_PIPES; i++) {
    if (!p->pipes[i].active)
      continue;

    float gapTop = p->pipes[i].gapY - p->pipes[i].gapSize / 2;
    float gapBot = p->pipes[i].gapY + p->pipes[i].gapSize / 2;

    // top body
    float topBodyHeight = gapTop - capH;
    if (p->textureBody.height > 0) {
      int topSplits = (int)(topBodyHeight / p->textureBody.height) + 2;
      for (int j = 0; j < topSplits; j++) {
        float tileY = j * p->textureBody.height;
        float tileH = p->textureBody.height;
        if (tileY + tileH > topBodyHeight)
          tileH = topBodyHeight - tileY;
        if (tileH <= 0)
          break;
        Rectangle src = {0, 0, p->textureBody.width, tileH};
        Rectangle dest = {p->pipes[i].posX, tileY, p->width, tileH};
        DrawTexturePro(p->textureBody, src, dest, (Vector2){0, 0}, 0.0f, WHITE);
      }
    }

    // top cap (flipped)
    Rectangle destTopCap = {p->pipes[i].posX, gapTop - capH, p->width, capH};
    DrawTexturePro(p->textureCap, srcCap, destTopCap, (Vector2){0, 0}, 0.0f,
                   WHITE);

    // bottom cap
    Rectangle destBotCap = {p->pipes[i].posX, gapBot, p->width, capH};
    DrawTexturePro(p->textureCap, srcCapFlipped, destBotCap, (Vector2){0, 0},
                   0.0f, WHITE);

    // bottom body
    float botBodyY = gapBot + capH;
    float botBodyHeight = groundY - botBodyY;
    if (p->textureBody.height > 0) {
      int botSplits = (int)(botBodyHeight / p->textureBody.height) + 2;
      for (int j = 0; j < botSplits; j++) {
        float tileY = botBodyY + j * p->textureBody.height;
        float tileH = p->textureBody.height;
        if (tileY + tileH > groundY)
          tileH = groundY - tileY;
        if (tileH <= 0)
          break;
        Rectangle src = {0, 0, p->textureBody.width, tileH};
        Rectangle dest = {p->pipes[i].posX, tileY, p->width, tileH};
        DrawTexturePro(p->textureBody, src, dest, (Vector2){0, 0}, 0.0f, WHITE);
      }
    }
  }
}
void UpdatePipe(Pipes *p, float groundY) {
  float dt = GetFrameTime();
  p->spawnTimer += dt;
  if (p->spawnTimer >= p->spawnDelay) {
    for (int i = 0; i < MAX_PIPES; i++) {
      if (!p->pipes[i].active) {
        p->pipes[i].active = true;
        p->pipes[i].hasPassed = false;
        p->pipes[i].gapY = GetRandomValue(p->pipes[i].gapSize / 2,
                                          groundY - p->pipes[i].gapSize / 2);
        p->pipes[i].posX = GetScreenWidth() + (float)p->width;
        break;
      }
    }
    p->spawnTimer -= p->spawnDelay;
  }
  for (int i = 0; i < MAX_PIPES; i++) {
    if (p->pipes[i].active) {
      p->pipes[i].posX -= p->speed * dt;
      if (p->pipes[i].posX < -p->width)
        p->pipes[i].active = false;
    }
  }
}
