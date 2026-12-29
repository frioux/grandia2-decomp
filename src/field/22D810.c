#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} BarVert;
extern BarVert gFieldBarSlideVerts[];
extern s16 gFieldBarSlideFrame;
extern s32 __fixunssfsi(f32);

void FieldBarSlideDraw(void) {
    BarVert *v;
    f32 t;
    f32 x;
    s32 alpha;
    s32 color;
    f32 offset;
    if (gFieldBarSlideFrame < 31) {
        t = gFieldBarSlideFrame;
        v = gFieldBarSlideVerts;
        offset = 319.0f - (t * 10.0f);
        x = offset;
        v[2].x = x;
        v[3].x = x;
        alpha = __fixunssfsi(__builtin_fabsf(t * 10.0f) * 0.8f);
        if (((u32) alpha) >= 0x100) {
            alpha = 0xFF;
        }
        color = 0x7FFFFFFF;
        color -= alpha << 8;
        offset = t * (-10.0f);
        color -= alpha << 16;
        v[2].color = color;
        v[3].color = color;
        x = 319.0f - offset;
        v[22].x = x;
        v[23].x = x;
        alpha = __fixunssfsi(__builtin_fabsf(offset) * 0.8f);
        if (((u32) alpha) >= 0x100) {
            alpha = 0xFF;
        }
        color = 0x7FFFFFFF;
        color -= alpha;
        color -= alpha << 8;
        v[22].color = color;
        v[23].color = color;
        ((void (*)(BarVert *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 1);
        ((void (*)(BarVert *, s32, s32)) (*((s32 *) 0x1005E4)))(&v[20], 4, 1);
    }
}
