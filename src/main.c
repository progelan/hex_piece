/* main.c — точка входа: окно, цикл, три вызова. */
#include "raylib.h"

#include "config.h"
#include "game.h"

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    SetWindowMinSize(WINDOW_MIN_W, WINDOW_MIN_H);
    SetTargetFPS(TARGET_FPS);

    Game game;
    GameInit(&game);

    while (!WindowShouldClose()) {
        GameUpdate(&game, GetFrameTime());
        GameDraw(&game);
    }

    CloseWindow();
    return 0;
}
