/* camera.h — орбитальная камера вокруг центра поля (arcball).
   Ориентация хранится кватернионом: так камера свободно вращается
   в любую сторону, без вырождения базиса и без «кувырка» через полюс. */
#ifndef CAMERA_H
#define CAMERA_H

#include "raylib.h"
#include "raymath.h"

typedef struct {
    Quaternion rot;    /* поворот вокруг центра поля */
    float      dist;   /* расстояние до центра */
} Orbit;

/* Собрать Camera3D из ориентации */
Camera3D OrbitCamera(Vector3 target, const Orbit *o);

/* Стартовый (домашний) вид из config.h */
Orbit OrbitHome(void);

/* Свободное вращение: тянем курсор из prev в cur */
void OrbitDrag(Orbit *o, Vector2 prev, Vector2 cur);

/* Поворот вокруг мировой оси — горизонт остаётся ровным */
void OrbitTurnWorld(Orbit *o, Vector3 axis, float angle);

/* Наклон с ограничением, чтобы стрелки не уводили камеру за полюс */
void OrbitTilt(Orbit *o, float delta);

/* Зум колесом: wheel>0 — приблизить */
void OrbitZoom(Orbit *o, float wheel);

#endif /* CAMERA_H */
