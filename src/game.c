#include "game.h"
#include "config.h"
#include "render.h"
#include "util.h"

#include <math.h>
#include <time.h>

/* ---------- Ввод ---------- */

/* Клетка под курсором; *ok = 0, если луч не попадает в плоскость стола */
static Piece PickHex(Camera3D cam, int *ok)
{
    Ray ray = GetScreenToWorldRay(GetMousePosition(), cam);
    *ok = 0;

    if (fabsf(ray.direction.y) < 1e-6f) return (Piece){ 0, 0 };

    float t = -ray.position.y / ray.direction.y;
    if (t <= 0.0f) return (Piece){ 0, 0 };

    *ok = 1;
    return HexWorldToPiece(ray.position.x + ray.direction.x * t,
                           ray.position.z + ray.direction.z * t);
}

/* Вращение камеры. Тачпад: Space + один палец или средняя кнопка.
   Мышь: правая кнопка. Плюс стрелки, свайп и колесо. */
static void UpdateCameraInput(Game *g, float dt)
{
    g->rotating = IsMouseButtonDown(MOUSE_BUTTON_RIGHT) ||
                  IsMouseButtonDown(MOUSE_BUTTON_MIDDLE) ||
                  (IsKeyDown(KEY_SPACE) && IsMouseButtonDown(MOUSE_BUTTON_LEFT));

    if (g->rotating) {
        Vector2 md  = GetMouseDelta();
        Vector2 cur = GetMousePosition();
        if (md.x != 0.0f || md.y != 0.0f)
            OrbitDrag(&g->orbit, (Vector2){ cur.x - md.x, cur.y - md.y }, cur);
    }

    /* Стрелки: влево/вправо — вокруг вертикали поля,
       вверх/вниз — наклон без заваливания горизонта */
    float turn = CAM_KEY_SPEED * dt;
    if (IsKeyDown(KEY_LEFT))  OrbitTurnWorld(&g->orbit, (Vector3){ 0, 1, 0 },  turn);
    if (IsKeyDown(KEY_RIGHT)) OrbitTurnWorld(&g->orbit, (Vector3){ 0, 1, 0 }, -turn);
    if (IsKeyDown(KEY_UP))    OrbitTilt(&g->orbit,  turn);
    if (IsKeyDown(KEY_DOWN))  OrbitTilt(&g->orbit, -turn);

    /* Колесо: вертикально — зум, горизонтальный свайп — поворот */
    Vector2 wheel = GetMouseWheelMoveV();
    if (wheel.y != 0.0f) OrbitZoom(&g->orbit, wheel.y);
    if (wheel.x != 0.0f)
        OrbitTurnWorld(&g->orbit, (Vector3){ 0, 1, 0 }, -wheel.x * CAM_WHEEL_TURN);

    if (IsKeyPressed(KEY_R)) g->orbit = g->orbitHome;
}

/* ---------- Игровая логика ---------- */

/* Фишка приземлилась: если на клетке ящик — переключить его
   и сменить цвет фишки на следующий из палитры */
static void OnPieceLanded(Game *g)
{
    int i = BoxFieldAt(&g->boxes, g->piece);
    if (i < 0) return;

    BoxFieldToggle(&g->boxes, i);
    g->pieceColor = (g->pieceColor + 1) % PIECE_PALETTE_N;

    g->boxFlash   = 1.0f;
    g->boxFlashAt = g->piece;
}

static void UpdateHop(Game *g, float dt)
{
    if (!g->hopActive) return;

    g->hopT += dt / HOP_DURATION;
    if (g->hopT < 1.0f) return;

    g->piece.q += HEX_STEP[g->hopDir][0];
    g->piece.r += HEX_STEP[g->hopDir][1];
    g->hopActive = 0;

    OnPieceLanded(g);
}

/* Взять следующий шаг из очереди */
static void StartNextHop(Game *g)
{
    if (g->hopActive || g->path.count == 0) return;

    g->hopDir    = g->path.dirs[0];
    g->hopActive = 1;
    g->hopT      = 0.0f;
    g->hopFrom   = HexWorld(g->piece.q, g->piece.r);
    g->hopTo     = HexWorld(g->piece.q + HEX_STEP[g->hopDir][0],
                            g->piece.r + HEX_STEP[g->hopDir][1]);

    HexPathPop(&g->path);
}

/* Клетка, где фишка окажется после текущего прыжка: от неё строятся
   и новый маршрут, и предпросмотр — иначе клик в полёте рвал бы анимацию */
static Piece PieceAfterCurrentHop(const Game *g)
{
    Piece p = g->piece;
    if (g->hopActive) {
        p.q += HEX_STEP[g->hopDir][0];
        p.r += HEX_STEP[g->hopDir][1];
    }
    return p;
}

static void UpdateSelection(Game *g)
{
    int ok = 0;
    g->hover      = PickHex(g->cam, &ok);
    g->hoverValid = ok && HexInField(g->hover);

    /* Клик выбирает клетку, только если это не начало вращения */
    if (g->hoverValid && !g->rotating && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Piece origin = PieceAfterCurrentHop(g);

        HexPathBuild(&g->path, origin, g->hover);
        g->target    = g->hover;
        g->hasTarget = (g->path.count > 0);
    }

    SetMouseCursor((g->hoverValid && !g->rotating) ? MOUSE_CURSOR_POINTING_HAND
                                                   : MOUSE_CURSOR_DEFAULT);
}

static void UpdatePreview(Game *g)
{
    g->previewFrom = PieceAfterCurrentHop(g);

    if (g->hoverValid && !g->rotating)
        HexPathBuild(&g->preview, g->previewFrom, g->hover);
    else
        g->preview.count = 0;
}

void GameUpdate(Game *g, float dt)
{
    UpdateCameraInput(g, dt);
    g->cam = OrbitCamera((Vector3){ 0, 0, 0 }, &g->orbit);

    UpdateHop(g, dt);
    if (!g->hopActive && g->path.count == 0) g->hasTarget = 0;

    BoxFieldUpdate(&g->boxes, g->piece, dt);
    if (IsKeyPressed(KEY_B))
        BoxFieldRespawn(&g->boxes, g->piece, BOX_START);

    StartNextHop(g);
    UpdateSelection(g);
    UpdatePreview(g);

    if (g->boxFlash > 0.0f) {
        g->boxFlash -= dt * 2.5f;
        if (g->boxFlash < 0.0f) g->boxFlash = 0.0f;
    }
}

/* ---------- Отрисовка ---------- */

static void DrawTiles(const Game *g)
{
    for (int q = -GRID_RADIUS; q <= GRID_RADIUS; q++)
    for (int r = -GRID_RADIUS; r <= GRID_RADIUS; r++) {
        Piece cell = { q, r };
        if (!HexInField(cell)) continue;

        Vector2 p = HexWorld(q, r);
        Color top = ((q - r) & 1) ? COLOR_TILE_A : COLOR_TILE_B;
        if (g->hoverValid && q == g->hover.q && r == g->hover.r)
            top = COLOR_TILE_HOVER;

        Color side = { (unsigned char)(top.r * 0.55f),
                       (unsigned char)(top.g * 0.55f),
                       (unsigned char)(top.b * 0.55f), 255 };

        DrawHexPrism((Vector3){ p.x, 0.0f, p.y }, HEX_TILE_R, HEX_TILE_H, top, side);
    }
}

static void DrawBoxes(const Game *g)
{
    for (int i = 0; i < BOX_MAX; i++) {
        const Box *b = &g->boxes.items[i];
        if (!b->active) continue;

        Vector2 p = HexWorld(b->cell.q, b->cell.r);
        DrawCrate((Vector3){ p.x, 0.0f, p.y }, b->lidT);
    }

    /* Ящик под курсором подсвечиваем сверху — иначе его закроет корпус */
    if (g->hoverValid && BoxFieldAt(&g->boxes, g->hover) >= 0) {
        Vector2 p = HexWorld(g->hover.q, g->hover.r);
        DrawHexMarker((Vector3){ p.x, BOX_H + PATH_Y_LINE, p.y },
                      HEX_TILE_R * 0.95f, COLOR_HOVER_RING);
    }
}

static void DrawOverlays(const Game *g)
{
    /* Вспышка на клетке, где только что сработал ящик */
    if (g->boxFlash > 0.0f) {
        Vector2 p = HexWorld(g->boxFlashAt.q, g->boxFlashAt.r);
        Color c = COLOR_BOX_FLASH;
        c.a = (unsigned char)(210 * g->boxFlash);

        DrawHexMarker((Vector3){ p.x, PATH_Y_FILL, p.y },
                      HEX_TILE_R * (0.95f + 0.35f * (1.0f - g->boxFlash)), c);
    }

    /* Маркер выбранной цели */
    if (g->hasTarget) {
        Vector2 p = HexWorld(g->target.q, g->target.r);
        float   y = BoxFieldRestHeight(&g->boxes, g->target);

        DrawHexMarker((Vector3){ p.x, y + MARK_Y, p.y },
                      HEX_TILE_R * 0.7f, COLOR_TARGET);
    }

    /* Путь: под курсором — предполагаемый, иначе — остаток маршрута */
    const HexPath *shown = (g->preview.count > 0) ? &g->preview : &g->path;
    if (shown->count == 0) return;

    float stepY[MAX_PATH];
    Piece cur = g->previewFrom;
    for (int i = 0; i < shown->count; i++) {
        cur.q += HEX_STEP[shown->dirs[i]][0];
        cur.r += HEX_STEP[shown->dirs[i]][1];
        stepY[i] = BoxFieldRestHeight(&g->boxes, cur);
    }

    DrawPathPulse(g->previewFrom, shown, stepY, (float)GetTime());
}

static void DrawPiece(const Game *g)
{
    /* На клетке с ящиком фишка стоит на его крышке. Базовая высота
       интерполируется между стартом и финишем прыжка. */
    Piece from = g->piece;
    Piece to   = PieceAfterCurrentHop(g);

    float restFrom = BoxFieldRestHeight(&g->boxes, from);
    float restTo   = BoxFieldRestHeight(&g->boxes, to);
    float t        = g->hopActive ? g->hopT : 0.0f;

    Vector2 pos;
    float hopY = 0.0f;

    if (g->hopActive) {
        pos.x = g->hopFrom.x + (g->hopTo.x - g->hopFrom.x) * t;
        pos.y = g->hopFrom.y + (g->hopTo.y - g->hopFrom.y) * t;
        hopY  = 4.0f * t * (1.0f - t) * HOP_HEIGHT;    /* парабола */
    } else {
        pos = HexWorld(g->piece.q, g->piece.r);
    }

    float baseY = restFrom + (restTo - restFrom) * t;
    float airY  = baseY + hopY;

    /* Мягкая тень под фишкой, сжимается в полёте */
    float shadow = PIECE_R * (1.0f - 0.35f * (hopY / HOP_HEIGHT));
    DrawCylinder((Vector3){ pos.x, baseY + 0.006f, pos.y },
                 shadow, shadow, 0.01f, 16, Fade(BLACK, 0.35f));

    /* Полусфера; дно и ободок выводятся из цвета купола */
    Color dome   = PIECE_PALETTE[g->pieceColor];
    Color bottom = { (unsigned char)(dome.r * 0.55f),
                     (unsigned char)(dome.g * 0.45f),
                     (unsigned char)(dome.b * 0.45f), 255 };
    Color rim    = { (unsigned char)(dome.r * 0.35f + 160),
                     (unsigned char)(dome.g * 0.35f + 160),
                     (unsigned char)(dome.b * 0.35f + 160), 255 };

    DrawHemisphere((Vector3){ pos.x, airY, pos.y }, PIECE_R, dome, bottom, rim);
}

static void DrawHud(const Game *g)
{
    int y = 20;

    DrawText("LMB move | Space/RMB rotate | wheel zoom | R reset", 20, y, 18, UI_TEXT);
    y += 25;
    DrawText(TextFormat("Hex: (%d, %d)", g->piece.q, g->piece.r), 20, y, 20, UI_TEXT);
    y += 25;

    if (g->hoverValid) {
        DrawText(TextFormat("Cursor: (%d, %d)", g->hover.q, g->hover.r),
                 20, y, 20, UI_TEXT_DIM);
        y += 25;
    }
    if (g->preview.count > 0) {
        DrawText(TextFormat("Path: %d", g->preview.count), 20, y, 20, UI_TEXT_PATH);
        y += 25;
    }

    DrawText(TextFormat("Boxes: %d  open: %d   [B] respawn",
                        BoxFieldCount(&g->boxes), BoxFieldOpenCount(&g->boxes)),
             20, y, 18, UI_TEXT_BOX);
}

void GameDraw(const Game *g)
{
    BeginDrawing();
    ClearBackground(COLOR_BG);
    BeginMode3D(g->cam);

    DrawTiles(g);
    DrawBoxes(g);
    DrawOverlays(g);
    DrawPiece(g);

    EndMode3D();
    DrawHud(g);
    EndDrawing();
}

void GameInit(Game *g)
{
    *g = (Game){0};

    g->orbitHome = OrbitHome();
    g->orbit     = g->orbitHome;
    g->cam       = OrbitCamera((Vector3){ 0, 0, 0 }, &g->orbit);

    /* Зерно из времени: иначе расклад ящиков повторялся бы каждый запуск */
    SetRandomSeed((unsigned int)time(NULL));
    BoxFieldRespawn(&g->boxes, g->piece, BOX_START);
}
