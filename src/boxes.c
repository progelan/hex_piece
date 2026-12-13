#include "boxes.h"

#include <string.h>

int BoxFieldAt(const BoxField *f, Piece cell)
{
    for (int i = 0; i < BOX_MAX; i++) {
        if (!f->items[i].active) continue;
        if (f->items[i].cell.q == cell.q && f->items[i].cell.r == cell.r) return i;
    }
    return -1;
}

int BoxFieldCount(const BoxField *f)
{
    int n = 0;
    for (int i = 0; i < BOX_MAX; i++) if (f->items[i].active) n++;
    return n;
}

int BoxFieldOpenCount(const BoxField *f)
{
    int n = 0;
    for (int i = 0; i < BOX_MAX; i++)
        if (f->items[i].active && f->items[i].open) n++;
    return n;
}

/* Случайная свободная клетка: внутри поля, не под ящиком, не под фишкой */
static int RandomFreeCell(const BoxField *f, Piece avoid, Piece *out)
{
    for (int tries = 0; tries < 240; tries++) {
        Piece p = { GetRandomValue(-GRID_RADIUS, GRID_RADIUS),
                    GetRandomValue(-GRID_RADIUS, GRID_RADIUS) };

        if (!HexInField(p)) continue;
        if (p.q == avoid.q && p.r == avoid.r) continue;
        if (BoxFieldAt(f, p) >= 0) continue;

        *out = p;
        return 1;
    }
    return 0;
}

int BoxFieldSpawn(BoxField *f, Piece avoid)
{
    Piece cell;
    if (!RandomFreeCell(f, avoid, &cell)) return -1;

    for (int i = 0; i < BOX_MAX; i++) {
        if (f->items[i].active) continue;

        f->items[i].active = 1;
        f->items[i].cell   = cell;
        f->items[i].open   = GetRandomValue(0, 99) < BOX_OPEN_CHANCE ? 1 : 0;
        f->items[i].lidT   = (float)f->items[i].open;
        return i;
    }
    return -1;
}

void BoxFieldRespawn(BoxField *f, Piece avoid, int count)
{
    memset(f, 0, sizeof *f);

    for (int i = 0; i < count; i++)
        if (BoxFieldSpawn(f, avoid) < 0) break;
}

void BoxFieldToggle(BoxField *f, int index)
{
    if (index < 0 || index >= BOX_MAX || !f->items[index].active) return;
    f->items[index].open = !f->items[index].open;
}

void BoxFieldUpdate(BoxField *f, Piece avoid, float dt)
{
    /* Крышки плавно едут к целевому положению */
    float step = dt / BOX_ANIM_SEC;
    for (int i = 0; i < BOX_MAX; i++) {
        Box *b = &f->items[i];
        if (!b->active) continue;

        float want = b->open ? 1.0f : 0.0f;
        if (b->lidT < want) {
            b->lidT += step;
            if (b->lidT > want) b->lidT = want;
        } else if (b->lidT > want) {
            b->lidT -= step;
            if (b->lidT < want) b->lidT = want;
        }
    }

    /* Новые ящики появляются, пока не набрался лимит */
    f->spawnTimer += dt;
    if (f->spawnTimer >= BOX_SPAWN_SEC) {
        f->spawnTimer = 0.0f;
        if (BoxFieldCount(f) < BOX_MAX)
            BoxFieldSpawn(f, avoid);
    }
}

float BoxFieldRestHeight(const BoxField *f, Piece cell)
{
    return BoxFieldAt(f, cell) >= 0 ? BOX_H : 0.0f;
}
