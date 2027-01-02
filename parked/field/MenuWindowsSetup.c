/* Parked: score 60. Order and code are the disc's; in the loop v1 and a0 are swapped (the entry's index
 * should get its register before the table's address) and -32.0f is in $f2 for $f0.
 * Without the second pri store the float is in $f0 but the `li 2` moves (score 110); v1/a0 stay swapped.
 * No change to the swap from: inline helpers (entry pointer, index, all 24 argument orders, whole-window
 * open), direct stores, table declarations (const, sized, 2D, byte array, in a struct), loop forms, types of
 * first/count/i, statement orders, levers, permuter (10 min from this, 8 min from the 110 form). */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} NJS_POINT3;
typedef struct  {
    f32 x;
    f32 y;
} NJS_POINT2;
typedef struct NJS_TEXLIST NJS_TEXLIST;
typedef struct  {
    s16 sx;
    s16 sy;
    s16 cx;
    s16 cy;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 texid;
    u16 attr;
} NJS_TEXANIM;
typedef struct  {
    NJS_POINT3 p;
    f32 sx;
    f32 sy;
    s32 ang;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} NJS_SPRITE;
typedef struct  {
    NJS_POINT2 *p;
    void *col;
    void *tex;
    u32 num;
} NJS_POINT2COL;
typedef struct  {
    f32 unk0;
    f32 unk4;
    f32 x;
    f32 y;
    f32 spriteY;
} ScreenScale;
extern ScreenScale gScreenScale[];
extern s32 gScreenScaleIndex;

typedef struct  {
    s32 unk0;
    s32 width;
    s32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 pri;
} MenuWindow;
typedef struct  {
    MenuWindow window;
    f32 dx;
    f32 dy;
    s32 frames;
} MovingWindow;
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out);
s32 SplitDigits(s32 value, u8 *digits);
extern MovingWindow *gMovingWindows;
extern u16 gMenuPage;
extern MenuWindow D_002423B0[];

static inline void SetWindow(MenuWindow *window, s32 width, s32 height, f32 x, f32 y) {
    window->width = width;
    window->height = height;
    window->x = x;
    window->y = y;
}

void MenuWindowsSetup(void) {
    MovingWindow *panel = gMovingWindows;
    s32 first = 0;
    s32 count = 0;
    s32 i;
    for (i = 0; i < 8; i++, panel++) {
        panel->window.unk0 = 0;
    }
    if (gMenuPage == 0xFFFF) {
        return;
    }
    panel = gMovingWindows;
    switch (gMenuPage & 0xF000) {
        case 0x6000:
            first += 3;
        case 0x5000:
            first += 3;
        case 0x4000:
            first += 2;
        case 0x3000:
            first += 5;
        case 0x2000:
            first += 3;
        case 0x1000:
            first += 1;
        case 0:
            break;
    }
    switch (gMenuPage & 0xF000) {
        case 0:
            count = 1;
            break;
        case 0x1000:
            count = 3;
            break;
        case 0x2000:
            count = 5;
            break;
        case 0x3000:
            count = 2;
            break;
        case 0x4000:
            count = 3;
            break;
        case 0x5000:
            count = 3;
            break;
        case 0x6000:
            count = 2;
            break;
    }
    for (i = 0; i < count; i++, panel++) {
        panel->window.unk0 = 2;
        panel->window.pri = -32.0f;
        *(s32 *)&panel->window.alpha = 0; /* matching quirk: the zeros are stored as integers */
        SetWindow(&panel->window, D_002423B0[first + i].width, D_002423B0[first + i].height, D_002423B0[first + i].x, D_002423B0[first + i].y);
        panel->window.pri = -32.0f; /* matching quirk: dropped by the compiler */
        *(s32 *)&panel->dx = 0;
        *(s32 *)&panel->dy = 0;
        panel->frames = 0;
    }
}
