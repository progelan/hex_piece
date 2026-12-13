/* config.h — все настройки игры в одном месте.
   Меняя значения здесь, вы не трогаете логику. */
#ifndef CONFIG_H
#define CONFIG_H

#include "raylib.h"

/* ---------- Поле ---------- */
#define GRID_RADIUS     5                 /* радиус поля в гексах (91 клетка) */

/* ---------- Фишка ---------- */
#define PIECE_R         0.40f             /* радиус полусферы */
#define HOP_DURATION    0.25f             /* длительность одного прыжка, с */
#define HOP_HEIGHT      0.70f             /* высота дуги прыжка */

/* ---------- Окно ---------- */
#define WINDOW_WIDTH    1200
#define WINDOW_HEIGHT   900
#define WINDOW_MIN_W    800
#define WINDOW_MIN_H    600
#define WINDOW_TITLE    "Hex Piece - Hemisphere"
#define TARGET_FPS      60

/* ---------- Геометрия гексов ---------- */
#define SQRT3           1.7320508f
#define HEX_X_SCALE     (SQRT3 * 0.5f)    /* шаг по X, ~0.8660 */
#define HEX_TILE_R      (0.96f / SQRT3)   /* радиус плитки, ~0.554 (2% зазора) */
#define HEX_TILE_H      0.08f             /* толщина плитки */
#define PI_F            3.14159265f

/* ---------- Путь ---------- */
#define MAX_PATH        64                /* с запасом: сетка R=5, путь <= 10 */
#define PATH_PULSE_HZ   2.3f              /* частота «дыхания» подсветки */
#define PATH_WAVE_LAG   0.6f              /* сдвиг фазы между клетками */

/* Высоты слоёв подсветки. Разнесены, чтобы не мерцало по глубине:
   при 24-битной глубине и дистанции ~17 это единственный надёжный способ. */
#define PATH_Y_FILL     0.004f
#define PATH_Y_LINE     0.012f
#define MARK_Y          0.018f

/* ---------- Ящики ---------- */
#define BOX_MAX         10                /* сколько всего помещается на поле */
#define BOX_START       5                 /* сколько появляется при старте */
#define BOX_SPAWN_SEC   2.5f              /* интервал появления новых */
#define BOX_OPEN_CHANCE 35                /* вероятность открытого, % */
#define BOX_HALF        0.34f             /* половина стороны основания */
#define BOX_H           0.40f             /* высота корпуса */
#define BOX_INNER_H     0.10f             /* высота внутреннего дна */
#define BOX_LID_T       0.055f            /* толщина крышки */
#define BOX_LID_OPEN    1.85f             /* угол открытой крышки, рад (~106°) */
#define BOX_ANIM_SEC    0.22f             /* время открытия/закрытия */

/* ---------- Камера (arcball) ---------- */
#define CAM_ARC_SPHERE    0.28f           /* радиус виртуальной сферы (доля меньшей стороны окна) */
#define CAM_DIST_MIN      8.0f
#define CAM_DIST_MAX      32.0f
#define CAM_ZOOM_STEP     1.2f
#define CAM_KEY_SPEED     1.6f            /* рад/с — поворот стрелками */
#define CAM_WHEEL_TURN    0.15f           /* рад на щелчок горизонтального скролла */
#define CAM_KEY_PITCH_MIN 10.0f           /* стрелки не кувыркают камеру через полюс */
#define CAM_KEY_PITCH_MAX 85.0f
#define CAM_FOVY          45.0f

/* Стартовый вид: взгляд на поле под 35° к горизонту */
#define CAM_HOME_YAW      0.0f
#define CAM_HOME_PITCH    35.0f
#define CAM_HOME_DIST     17.5f

/* ---------- Палитра ---------- */
/* Цвет фишки меняется по кругу, когда она попадает на ящик */
static const Color PIECE_PALETTE[] = {
    { 210,  80,  80, 255 },   /* красный */
    { 232, 140,  58, 255 },   /* оранжевый */
    { 226, 208,  70, 255 },   /* жёлтый */
    { 110, 200, 100, 255 },   /* зелёный */
    {  80, 200, 200, 255 },   /* бирюзовый */
    { 100, 140, 232, 255 },   /* синий */
    { 172, 112, 220, 255 },   /* фиолетовый */
    { 226, 112, 178, 255 }    /* розовый */
};
#define PIECE_PALETTE_N ((int)(sizeof PIECE_PALETTE / sizeof *PIECE_PALETTE))

/* Цвета сцены */
#define COLOR_BG          ((Color){ 25,  28,  38, 255 })
#define COLOR_TILE_A      ((Color){ 70, 120,  70, 255 })
#define COLOR_TILE_B      ((Color){ 55,  95,  55, 255 })
#define COLOR_TILE_HOVER  ((Color){ 115, 175, 115, 255 })
#define COLOR_TARGET      ((Color){ 245, 235, 190, 255 })
#define COLOR_HOVER_RING  ((Color){ 185, 225, 165, 210 })
#define COLOR_BOX_FLASH   ((Color){ 250, 226, 150, 0 })   /* альфа задаётся на месте */

#define BOX_COLOR_SIDE    ((Color){ 122,  86,  54, 255 })
#define BOX_COLOR_LID     ((Color){ 186, 141,  95, 255 })
#define BOX_COLOR_INNER   ((Color){  62,  42,  26, 255 })

/* Цвета интерфейса */
#define UI_TEXT           ((Color){ 245, 245, 245, 255 })
#define UI_TEXT_DIM       ((Color){ 170, 170, 170, 255 })
#define UI_TEXT_PATH      ((Color){ 200, 215, 170, 255 })
#define UI_TEXT_BOX       ((Color){ 210, 185, 145, 255 })

#endif /* CONFIG_H */
