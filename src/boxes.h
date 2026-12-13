/* boxes.h — ящики на поле: случайный спавн, состояние крышки, анимация.
   Ящик стоит на клетке и бывает закрытым или открытым. */
#ifndef BOXES_H
#define BOXES_H

#include "config.h"
#include "hex.h"

typedef struct {
    int   active;    /* ящик существует */
    Piece cell;      /* клетка, где он стоит */
    int   open;      /* целевое состояние: 0 — закрыт, 1 — открыт */
    float lidT;      /* текущий угол крышки, 0..1 (плавная анимация) */
} Box;

typedef struct {
    Box   items[BOX_MAX];
    float spawnTimer;
} BoxField;

/* Пересоздать поле: count случайных ящиков, не на клетке avoid */
void BoxFieldRespawn(BoxField *f, Piece avoid, int count);

/* Добавить один ящик. Возвращает индекс или -1, если места нет */
int BoxFieldSpawn(BoxField *f, Piece avoid);

/* Индекс ящика на клетке или -1 */
int BoxFieldAt(const BoxField *f, Piece cell);

int BoxFieldCount(const BoxField *f);
int BoxFieldOpenCount(const BoxField *f);

/* Переключить состояние ящика по индексу */
void BoxFieldToggle(BoxField *f, int index);

/* Анимация крышек + появление новых по таймеру */
void BoxFieldUpdate(BoxField *f, Piece avoid, float dt);

/* Высота, на которой стоит предмет в этой клетке (0 или крышка ящика) */
float BoxFieldRestHeight(const BoxField *f, Piece cell);

#endif /* BOXES_H */
