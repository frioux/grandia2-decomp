// Parked: score 295. The store of the angle and two address loads are scheduled earlier on the disc.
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
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Argb181CE0;
extern NJS_TEXLIST D_00187C60;
extern NJS_TEXANIM D_0018C180;
extern s32 D_0018F070;

void func_00181CE0(void) {
    if (!((*(*((s32 **) 0x104018))) & 1)) {
        Argb181CE0 color;
        NJS_SPRITE sprite;
        sprite.ang = 0;
        sprite.tanim = &D_0018C180;
        sprite.tlist = &D_00187C60;
        sprite.p.x = 177.0f;
        sprite.p.y = 328.0f;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.z = 0;
        ((void (*)(s32)) (*((s32 *) 0x100594)))(4);
        ((void (*)(u32, s32)) (*((s32 *) 0x10097C)))(0xFFFFFFFF, 0x100000);
        D_0018F070 += 4;
        if ((D_0018F070 % 360) < 180) {
            color.a = 1.0f;
        } else {
            color.a = ((f32 (*)(f32)) (*((s32 *) 0x101978)))((D_0018F070 * 3.141592f) / 180.0f) + 1.0f;
        }
        color.b = 1.0f;
        color.g = 1.0f;
        color.r = 1.0f;
        ((void (*)(Argb181CE0 *)) (*((s32 *) 0x100980)))(&color);
        ((void (*)(NJS_SPRITE *, s32, f32, u32)) (*((s32 *) 0x100614)))(&sprite, 10, -16.0f, 0x22);
        ((void (*)(s32)) (*((s32 *) 0x100594)))(0);
    }
}
