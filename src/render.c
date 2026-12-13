#include "render.h"
#include "config.h"

#include "raymath.h"
#include "rlgl.h"

#include <math.h>

/* Вершины правильного гекса в плоскости (x, z) вокруг c */
static void HexRing(Vector3 c, float radius, Vector3 *out)
{
    for (int i = 0; i < 6; i++) {
        float a = (float)i * 60.0f * DEG2RAD;
        out[i] = (Vector3){ c.x + radius * cosf(a), c.y, c.z + radius * sinf(a) };
    }
}

void DrawHexPrism(Vector3 c, float radius, float thickness,
                  Color top, Color side)
{
    Vector3 v[6];
    HexRing(c, radius, v);

    rlBegin(RL_TRIANGLES);

    /* Крышка — веером от центра */
    rlColor4ub(top.r, top.g, top.b, top.a);
    for (int i = 0; i < 6; i++) {
        int j = (i + 1) % 6;
        rlVertex3f(c.x, c.y, c.z);
        rlVertex3f(v[j].x, v[j].y, v[j].z);
        rlVertex3f(v[i].x, v[i].y, v[i].z);
    }

    /* Боковые грани */
    rlColor4ub(side.r, side.g, side.b, side.a);
    for (int i = 0; i < 6; i++) {
        int j = (i + 1) % 6;
        Vector3 a0 = v[i], a1 = v[j];
        Vector3 b0 = { a0.x, c.y - thickness, a0.z };
        Vector3 b1 = { a1.x, c.y - thickness, a1.z };

        rlVertex3f(a0.x, a0.y, a0.z);
        rlVertex3f(b1.x, b1.y, b1.z);
        rlVertex3f(b0.x, b0.y, b0.z);

        rlVertex3f(a0.x, a0.y, a0.z);
        rlVertex3f(a1.x, a1.y, a1.z);
        rlVertex3f(b1.x, b1.y, b1.z);
    }

    /* Дно: без него при взгляде снизу поле просвечивает насквозь,
       потому что в raylib включён backface culling */
    rlColor4ub((unsigned char)(side.r * 0.8f),
               (unsigned char)(side.g * 0.8f),
               (unsigned char)(side.b * 0.8f), side.a);
    for (int i = 0; i < 6; i++) {
        int j = (i + 1) % 6;
        rlVertex3f(c.x, c.y - thickness, c.z);
        rlVertex3f(v[i].x, c.y - thickness, v[i].z);
        rlVertex3f(v[j].x, c.y - thickness, v[j].z);
    }

    rlEnd();
}

void DrawHexMarker(Vector3 c, float radius, Color col)
{
    Vector3 v[6];
    HexRing(c, radius, v);

    rlBegin(RL_LINES);
    rlColor4ub(col.r, col.g, col.b, col.a);
    for (int i = 0; i < 6; i++) {
        int j = (i + 1) % 6;
        rlVertex3f(v[i].x, v[i].y, v[i].z);
        rlVertex3f(v[j].x, v[j].y, v[j].z);
    }
    rlEnd();
}

void DrawHexFill(Vector3 c, float radius, Color col)
{
    Vector3 v[6];
    HexRing(c, radius, v);

    rlBegin(RL_TRIANGLES);
    rlColor4ub(col.r, col.g, col.b, col.a);
    for (int i = 0; i < 6; i++) {
        int j = (i + 1) % 6;

        /* Обе намотки: видимая половина пройдёт отсечение,
           а альфа применится ровно один раз */
        rlVertex3f(c.x, c.y, c.z);
        rlVertex3f(v[j].x, v[j].y, v[j].z);
        rlVertex3f(v[i].x, v[i].y, v[i].z);

        rlVertex3f(c.x, c.y, c.z);
        rlVertex3f(v[i].x, v[i].y, v[i].z);
        rlVertex3f(v[j].x, v[j].y, v[j].z);
    }
    rlEnd();
}

void DrawHemisphere(Vector3 c, float r, Color dome, Color bottom, Color rim)
{
    const int slices = 28;
    const int stacks = 8;

    rlBegin(RL_TRIANGLES);

    /* Купол — кольца от экватора к полюсу */
    rlColor4ub(dome.r, dome.g, dome.b, dome.a);
    for (int i = 0; i < stacks; i++) {
        float phi0 = ((float)i       / stacks) * (PI_F * 0.5f);
        float phi1 = ((float)(i + 1) / stacks) * (PI_F * 0.5f);
        float r0 = r * cosf(phi0), y0 = r * sinf(phi0);
        float r1 = r * cosf(phi1), y1 = r * sinf(phi1);

        for (int j = 0; j < slices; j++) {
            float th0 = ((float)j       / slices) * 2.0f * PI_F;
            float th1 = ((float)(j + 1) / slices) * 2.0f * PI_F;

            Vector3 p00 = { c.x + r0 * cosf(th0), c.y + y0, c.z + r0 * sinf(th0) };
            Vector3 p01 = { c.x + r0 * cosf(th1), c.y + y0, c.z + r0 * sinf(th1) };
            Vector3 p10 = { c.x + r1 * cosf(th0), c.y + y1, c.z + r1 * sinf(th0) };
            Vector3 p11 = { c.x + r1 * cosf(th1), c.y + y1, c.z + r1 * sinf(th1) };

            rlVertex3f(p00.x, p00.y, p00.z);
            rlVertex3f(p10.x, p10.y, p10.z);
            rlVertex3f(p11.x, p11.y, p11.z);

            rlVertex3f(p00.x, p00.y, p00.z);
            rlVertex3f(p11.x, p11.y, p11.z);
            rlVertex3f(p01.x, p01.y, p01.z);
        }
    }

    /* Плоское дно */
    rlColor4ub(bottom.r, bottom.g, bottom.b, bottom.a);
    for (int j = 0; j < slices; j++) {
        float th0 = ((float)j       / slices) * 2.0f * PI_F;
        float th1 = ((float)(j + 1) / slices) * 2.0f * PI_F;
        Vector3 p0 = { c.x + r * cosf(th0), c.y, c.z + r * sinf(th0) };
        Vector3 p1 = { c.x + r * cosf(th1), c.y, c.z + r * sinf(th1) };

        rlVertex3f(c.x, c.y, c.z);
        rlVertex3f(p0.x, p0.y, p0.z);
        rlVertex3f(p1.x, p1.y, p1.z);
    }
    rlEnd();

    /* Тонкий ободок по краю дна — для чёткой границы */
    rlBegin(RL_LINES);
    rlColor4ub(rim.r, rim.g, rim.b, rim.a);
    for (int j = 0; j < slices; j++) {
        float th0 = ((float)j       / slices) * 2.0f * PI_F;
        float th1 = ((float)(j + 1) / slices) * 2.0f * PI_F;
        rlVertex3f(c.x + r * cosf(th0), c.y, c.z + r * sinf(th0));
        rlVertex3f(c.x + r * cosf(th1), c.y, c.z + r * sinf(th1));
    }
    rlEnd();
}

/* Четырёхугольник по обходу — между rlBegin/rlEnd */
static void Quad(Vector3 a, Vector3 b, Vector3 c, Vector3 d)
{
    rlVertex3f(a.x, a.y, a.z); rlVertex3f(b.x, b.y, b.z); rlVertex3f(c.x, c.y, c.z);
    rlVertex3f(a.x, a.y, a.z); rlVertex3f(c.x, c.y, c.z); rlVertex3f(d.x, d.y, d.z);
}

/* Точка крышки: dz — вдоль крышки от петли, dy — по толщине вверх */
static Vector3 LidPoint(float x, float zHinge, float yTop,
                        float dz, float dy, float ct, float st)
{
    return (Vector3){ x, yTop + dy * ct - dz * st, zHinge + dy * st + dz * ct };
}

void DrawCrate(Vector3 c, float openT)
{
    const float h  = BOX_HALF;
    const float yb = c.y;
    const float yt = c.y + BOX_H;
    const float x0 = c.x - h, x1 = c.x + h;
    const float z0 = c.z - h, z1 = c.z + h;

    /* Ящик виден с любой стороны: отключаем отсечение, иначе
       внутренние грани и дно «съедаются» */
    rlDisableBackfaceCulling();
    rlBegin(RL_TRIANGLES);

    /* Корпус: 4 стенки + дно */
    rlColor4ub(BOX_COLOR_SIDE.r, BOX_COLOR_SIDE.g, BOX_COLOR_SIDE.b, 255);
    Quad((Vector3){ x0, yb, z0 }, (Vector3){ x1, yb, z0 },
         (Vector3){ x1, yt, z0 }, (Vector3){ x0, yt, z0 });
    Quad((Vector3){ x1, yb, z0 }, (Vector3){ x1, yb, z1 },
         (Vector3){ x1, yt, z1 }, (Vector3){ x1, yt, z0 });
    Quad((Vector3){ x1, yb, z1 }, (Vector3){ x0, yb, z1 },
         (Vector3){ x0, yt, z1 }, (Vector3){ x1, yt, z1 });
    Quad((Vector3){ x0, yb, z1 }, (Vector3){ x0, yb, z0 },
         (Vector3){ x0, yt, z0 }, (Vector3){ x0, yt, z1 });
    Quad((Vector3){ x0, yb, z1 }, (Vector3){ x1, yb, z1 },
         (Vector3){ x1, yb, z0 }, (Vector3){ x0, yb, z0 });

    /* Внутреннее дно — видно, когда крышка поднята */
    if (openT > 0.02f) {
        float yi = yb + BOX_INNER_H;
        float ih = h - 0.03f;

        rlColor4ub(BOX_COLOR_INNER.r, BOX_COLOR_INNER.g, BOX_COLOR_INNER.b, 255);
        Quad((Vector3){ c.x - ih, yi, z1 - 0.03f },
             (Vector3){ c.x + ih, yi, z1 - 0.03f },
             (Vector3){ c.x + ih, yi, z0 + 0.03f },
             (Vector3){ c.x - ih, yi, z0 + 0.03f });
    }

    /* Крышка на петле у дальней стенки (z0) */
    float th = -BOX_LID_OPEN * openT;
    float ct = cosf(th), st = sinf(th);
    float t  = BOX_LID_T;

    Vector3 a0 = LidPoint(x0, z0, yt, 0.0f,    0.0f, ct, st);
    Vector3 a1 = LidPoint(x1, z0, yt, 0.0f,    0.0f, ct, st);
    Vector3 a2 = LidPoint(x1, z0, yt, 2.0f*h,  0.0f, ct, st);
    Vector3 a3 = LidPoint(x0, z0, yt, 2.0f*h,  0.0f, ct, st);
    Vector3 b0 = LidPoint(x0, z0, yt, 0.0f,    t,    ct, st);
    Vector3 b1 = LidPoint(x1, z0, yt, 0.0f,    t,    ct, st);
    Vector3 b2 = LidPoint(x1, z0, yt, 2.0f*h,  t,    ct, st);
    Vector3 b3 = LidPoint(x0, z0, yt, 2.0f*h,  t,    ct, st);

    rlColor4ub(BOX_COLOR_LID.r, BOX_COLOR_LID.g, BOX_COLOR_LID.b, 255);
    Quad(b0, b1, b2, b3);   /* верхняя плоскость */
    Quad(a0, a3, a2, a1);   /* низ */
    Quad(a0, a1, b1, b0);   /* торец у петли */
    Quad(a3, a2, b2, b3);   /* дальний торец */
    Quad(a1, a2, b2, b1);   /* бок +x */
    Quad(a0, a3, b3, b0);   /* бок -x */

    rlEnd();
    rlEnableBackfaceCulling();
}

/* Цвет и масштаб клетки пути в момент t для шага step из steps.
   Смесь общего «дыхания» и волны, бегущей от фишки к цели. */
static Color PathPulse(float t, int step, int steps, float *scale)
{
    float phase  = t * 2.0f * PI_F * PATH_PULSE_HZ;
    float breath = 0.5f + 0.5f * sinf(phase);
    float wave   = 0.5f + 0.5f * sinf(phase - (float)step * PATH_WAVE_LAG);
    float k      = 0.55f * breath + 0.45f * wave;

    /* У старта — холодный зелёный, у цели — тёплый жёлтый */
    float f = (steps > 1) ? (float)step / (float)(steps - 1) : 1.0f;

    Color col;
    col.r = (unsigned char)(118 + 132 * f);
    col.g = (unsigned char)(226 -  10 * f);
    col.b = (unsigned char)(162 -  42 * f);
    col.a = (unsigned char)( 44 + 108 * k);

    if (scale) *scale = 0.80f + 0.10f * k;
    return col;
}

void DrawPathPulse(Piece from, const HexPath *path, const float *stepY, float t)
{
    Piece cur = from;

    for (int i = 0; i < path->count; i++) {
        cur.q += HEX_STEP[path->dirs[i]][0];
        cur.r += HEX_STEP[path->dirs[i]][1];

        Vector2 p = HexWorld(cur.q, cur.r);
        float   scale = 1.0f;
        Color   col   = PathPulse(t, i, path->count, &scale);
        float   y     = stepY ? stepY[i] : 0.0f;

        DrawHexFill((Vector3){ p.x, y + PATH_Y_FILL, p.y }, HEX_TILE_R * scale, col);

        Color line = { col.r, col.g, col.b, (unsigned char)(col.a * 0.9f) };
        DrawHexMarker((Vector3){ p.x, y + PATH_Y_LINE, p.y }, HEX_TILE_R * scale, line);
    }
}
