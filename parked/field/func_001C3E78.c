/* Score 75: two saved registers swapped (the save data and the selling flag) and the order of the two argument
   set-ups before the first call. The if with two identical arms is there for register allocation. */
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
typedef struct  {
    u8 unk0[4];
    s32 money;
} SaveItems;
extern SaveItems *gSaveData;
extern MovingWindow *gMovingWindows;
extern s32 D_00246BCC;
extern u8 gShopScreen;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM D_00238370[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern void func_00222518(f32 *a, f32 *b);
extern void MenuMovingWindowDraw(MovingWindow *window, s32 style);
extern void MenuMovingWindowDrawDivider(MovingWindow *window, s32 style);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);

void ShopDrawTotals(void) {
    NJS_SPRITE sprite;
    f32 a;
    f32 b;
    SaveItems *save;
    s32 selling = D_00246BCC;
    MovingWindow *window = gMovingWindows;
    s32 i;

    sprite.tanim = D_00238370;
    save = gSaveData;
    sprite.tlist = &gMenuTexList;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    func_00222518(&a, &b);
    for (i = 4; i >= 0; i--, window++) {
        MenuMovingWindowDraw(window, 0);
    }
    MenuMovingWindowDrawDivider(window, 0);
    window = gMovingWindows;
    if ((window->frames == 0) && (b == 0.0f)) {
        sprite.p.x = 32.0f;
        sprite.p.y = 40.0f;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        sprite.tlist = &gMenuTextTexList;
        sprite.p.x = 70.0f;
        sprite.p.y = 44.0f;
        sprite.tanim = D_00238370;
        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
        D_00238370[2].texid = 13;
        sprite.p.x = window[1].window.x + 120.0f;
        if (gShopScreen != 0x30) {
            sprite.p.y = window[1].window.y - 48.0f;
        } else {
            sprite.p.y = window[2].window.y - 48.0f;
        }
        do {
        }
        while (0);
        DrawSprite2D(&sprite, 2, -16.0f, 0x22);
        sprite.p.x += 108.0f;
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuDigitAnim;
        MenuDrawNumber(save->money, &sprite, -16.0f, 1, 7);
        DrawSprite2D(&sprite, 24, -16.0f, 0x22);
    }
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = D_00238370;
    if ((gShopScreen == 0) || (selling != 0)) {
        if (window || gShopScreen) {
            sprite.p.x = window[2].window.x + 48.0f;
            sprite.p.y = window[2].window.y;
        } else {
            sprite.p.x = window[2].window.x + 48.0f;
            sprite.p.y = window[2].window.y;
        }
    } else {
        sprite.p.x = window[2].window.x + 96.0f;
        sprite.p.y = window[2].window.y + 24.0f;
    }
    if (selling == 0) {
        DrawSprite2D(&sprite, 8, -16.0f, 0x22);
    } else {
        DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    }
}
