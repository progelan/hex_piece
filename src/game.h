/* game.h — состояние игры и его жизненный цикл.
   main.c знает только три функции: GameInit / GameUpdate / GameDraw. */
#ifndef GAME_H
#define GAME_H

#include "raylib.h"

#include "boxes.h"
#include "camera.h"
#include "hex.h"

typedef struct {
    /* --- Камера --- */
    Orbit orbit;
    Orbit orbitHome;

    /* --- Фишка --- */
    Piece piece;
    int   pieceColor;          /* индекс в PIECE_PALETTE */

    /* --- Текущий прыжок --- */
    int   hopActive;
    int   hopDir;
    float hopT;                /* 0..1 */
    Vector2 hopFrom, hopTo;

    /* --- Выбранный маршрут --- */
    HexPath path;
    Piece   target;
    int     hasTarget;

    /* --- Предпросмотр под курсором --- */
    HexPath preview;
    Piece   previewFrom;
    Piece   hover;
    int     hoverValid;

    /* --- Ящики --- */
    BoxField boxes;

    /* --- Вспышка при срабатывании ящика --- */
    float boxFlash;
    Piece boxFlashAt;

    /* --- Для отрисовки --- */
    Camera3D cam;
    int      rotating;
} Game;

void GameInit(Game *g);
void GameUpdate(Game *g, float dt);
void GameDraw(const Game *g);

#endif /* GAME_H */
