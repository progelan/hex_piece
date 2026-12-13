#include "hex.h"

#include <math.h>
#include <stdlib.h>

const int HEX_STEP[6][2] = {
    { 1,  0 }, { 1, -1 }, { 0, -1 },
    { -1, 0 }, { -1, 1 }, { 0,  1 }
};

Vector2 HexWorld(int q, int r)
{
    return (Vector2){ HEX_X_SCALE * (float)q, (float)r + 0.5f * (float)q };
}

int HexDist(int q, int r)
{
    int s = -q - r;
    int a = abs(q), b = abs(r), c = abs(s);
    int m = a > b ? a : b;
    return c > m ? c : m;
}

Piece HexRound(float qf, float rf)
{
    float sf = -qf - rf;

    int q = (int)lroundf(qf);
    int r = (int)lroundf(rf);
    int s = (int)lroundf(sf);

    /* Правим ту ось, которая «промахнулась» сильнее всего */
    float dq = fabsf((float)q - qf);
    float dr = fabsf((float)r - rf);
    float ds = fabsf((float)s - sf);

    if (dq > dr && dq > ds) q = -r - s;
    else if (dr > ds)       r = -q - s;

    return (Piece){ q, r };
}

Piece HexWorldToPiece(float x, float z)
{
    float qf = x / HEX_X_SCALE;
    float rf = z - 0.5f * qf;
    return HexRound(qf, rf);
}

int HexInField(Piece p)
{
    return HexDist(p.q, p.r) <= GRID_RADIUS;
}

int HexPathBuild(HexPath *out, Piece from, Piece to)
{
    out->count = 0;

    Piece cur = from;
    while (out->count < MAX_PATH) {
        int dist = HexDist(cur.q - to.q, cur.r - to.r);
        if (dist == 0) break;

        /* Жадный шаг: на гекс-сетке сосед, ближайший к цели,
           всегда уменьшает расстояние ровно на 1 */
        int bestDir = -1, bestDist = dist;
        for (int d = 0; d < 6; d++) {
            int nq = cur.q + HEX_STEP[d][0];
            int nr = cur.r + HEX_STEP[d][1];
            int nd = HexDist(nq - to.q, nr - to.r);
            if (nd < bestDist) { bestDist = nd; bestDir = d; }
        }
        if (bestDir < 0) break;          /* страховка от зацикливания */

        out->dirs[out->count++] = bestDir;
        cur.q += HEX_STEP[bestDir][0];
        cur.r += HEX_STEP[bestDir][1];
    }
    return out->count;
}

void HexPathPop(HexPath *out)
{
    if (out->count <= 1) { out->count = 0; return; }

    for (int i = 1; i < out->count; i++)
        out->dirs[i - 1] = out->dirs[i];
    out->count--;
}

Piece HexAlong(Piece from, const HexPath *path, int n)
{
    Piece cur = from;
    int end = (n < path->count) ? n : path->count;

    for (int i = 0; i < end; i++) {
        cur.q += HEX_STEP[path->dirs[i]][0];
        cur.r += HEX_STEP[path->dirs[i]][1];
    }
    return cur;
}
