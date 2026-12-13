/* hex.h — аксиальные координаты гексагонального поля и поиск пути.
   Поле плоское (y = 0), гексы «pointy-top» со стыковкой по граням. */
#ifndef HEX_H
#define HEX_H

#include "raylib.h"
#include "config.h"

/* Клетка в аксиальных координатах (q, r). Третья ось s = -q-r. */
typedef struct { int q, r; } Piece;

/* Шаги в 6 соседних клеток по часовой стрелке */
extern const int HEX_STEP[6][2];

/* Центр клетки в мировых координатах (x, z) — y всегда 0 */
Vector2 HexWorld(int q, int r);

/* Расстояние в гексах между (0,0) и (q,r) */
int HexDist(int q, int r);

/* Ближайшая клетка к дробным аксиальным координатам */
Piece HexRound(float qf, float rf);

/* Мировая точка на плоскости стола -> клетка */
Piece HexWorldToPiece(float x, float z);

/* Клетка принадлежит полю? */
int HexInField(Piece p);

/* --- Путь --- */

typedef struct {
    int dirs[MAX_PATH];   /* направления шагов */
    int count;
} HexPath;

/* Кратчайший путь from -> to. Возвращает число шагов (0 — уже на месте). */
int HexPathBuild(HexPath *out, Piece from, Piece to);

/* Снять первый шаг очереди */
void HexPathPop(HexPath *out);

/* Клетка после n шагов пути */
Piece HexAlong(Piece from, const HexPath *path, int n);

#endif /* HEX_H */
