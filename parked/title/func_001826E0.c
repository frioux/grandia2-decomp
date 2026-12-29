/* Parked: score 855. The two 16s are in saved registers in the disc. */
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
extern void *gMenuBackgroundUv;
extern void *gMenuBackground;
extern NJS_TEXANIM D_0018A3D8[8][16];
extern void *TitleHeapAlloc(s32 size);

void MenuBackgroundAlloc(void) {
    s32 i;
    s32 j;
    void *block;
    s32 w;
    s32 h;
    w = 16;
    h = 16;
    gMenuBackgroundUv = (block = TitleHeapAlloc(0x20));
    gMenuBackground = (block = TitleHeapAlloc(0x74));
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 16; j++) {
            D_0018A3D8[i][j].sx = w;
            D_0018A3D8[i][j].sy = h;
            D_0018A3D8[i][j].cx = 0;
            D_0018A3D8[i][j].cy = 0;
            D_0018A3D8[i][j].u1 = (j * w) + 1;
            D_0018A3D8[i][j].v1 = (i * h) + 1;
            D_0018A3D8[i][j].u2 = (j * w) + 16;
            D_0018A3D8[i][j].v2 = (i * 16) + 16;
            D_0018A3D8[i][j].texid = 4;
            D_0018A3D8[i][j].attr = 0;
        }
    }
}
