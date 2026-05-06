#include <raylib.h>

#include "game.h"

int main() {
  const int screen_width = 800;
  const int screen_height = 900;

  InitWindow(screen_width, screen_height, "Flappy Bird");
  SetExitKey(KEY_Q);
  InitAudioDevice();

  Game game = InitGame();
  LoadGame(&game);

  while (!WindowShouldClose()) {
    UpdateGame(&game);

    BeginDrawing();
    ClearBackground(BLACK);
    DrawGame(&game);
    EndDrawing();
  }

  CloseGame(&game);
  CloseAudioDevice();
  CloseWindow();
  return 0;
}
