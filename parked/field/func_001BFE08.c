/* Score 425: right length; registers, operands or order differ. */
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
extern MovingWindow *D_0023848C;
extern u16 D_002397EC;
extern MenuWindow D_002423B0[];

inline static void SetWindow(MenuWindow *window, f32 y, s32 width, s32 height, f32 x) {
    window->width = width;
    window->height = height;
    window->x = x;
    window->y = y;
}

void func_001BFE08(void) {
    MovingWindow *panel = D_0023848C;
    //P
    s32 first = 0;
    s32 count = 0;
    s32 i;
    //E
    for (i = 0; i < 8; i++, panel++) {
        panel->window.unk0 = 0;
    }
    if (D_002397EC == 0xFFFF) {
        return;
    }
    panel = D_0023848C;
    switch (D_002397EC & 0xF000) {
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
    switch (D_002397EC & 0xF000) {
        case 0:
            count = 1;
            break;
        case 0x2000:
            count = 5;
            break;
        case 0x1000:
        case 0x4000:
        case 0x5000:
            count = 3;
            break;
        case 0x3000:
        case 0x6000:
            count = 2;
            break;
    }
    for (i = 0; i < count; i++, panel++) {
        //P
        panel->window.unk0 = 2;
        panel->window.pri = -32.0f;
        panel->window.alpha = 0.0f;
        //E
        //{
        SetWindow(&panel->window, D_002423B0[first + i].y, D_002423B0[first + i].width, D_002423B0[first + i].height, D_002423B0[first + i].x);
        //|
        {
            MenuWindow *w = &D_002423B0[first + i];

            SetWindow(&panel->window, w->y, w->width, w->height, w->x);
        }
        //|
        panel->window.width = D_002423B0[first + i].width;
        panel->window.height = D_002423B0[first + i].height;
        panel->window.x = D_002423B0[first + i].x;
        panel->window.y = D_002423B0[first + i].y;
        //}
        panel->dx = 0.0f;
        panel->dy = 0.0f;
        panel->frames = 0;
    }
}
