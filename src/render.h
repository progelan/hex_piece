/* render.h — вся низкоуровневая 3D-отрисовка через rlgl.
   Модуль ничего не знает о состоянии игры: только чистые примитивы. */
#ifndef RENDER_H
#define RENDER_H

#include "raylib.h"
#include "hex.h"

/* Гексагональная плитка-призма */
void DrawHexPrism(Vector3 c, float radius, float thickness,
                  Color top, Color side);

/* Только контур гекса (RL_LINES) */
void DrawHexMarker(Vector3 c, float radius, Color col);

/* Только заливка гекса; грани выводятся в обе стороны,
   чтобы альфа применилась ровно один раз при любом ракурсе */
void DrawHexFill(Vector3 c, float radius, Color col);

/* Полусфера: плоское дно в точке c, купол вверх */
void DrawHemisphere(Vector3 c, float r, Color dome, Color bottom, Color rim);

/* Ящик: openT = 0 — закрыт, 1 — крышка откинута назад */
void DrawCrate(Vector3 c, float openT);

/* Подсветка пути с пульсацией.
   stepY[i] — базовая высота клетки шага i (крышка ящика или 0). */
void DrawPathPulse(Piece from, const HexPath *path, const float *stepY, float t);

#endif /* RENDER_H */
