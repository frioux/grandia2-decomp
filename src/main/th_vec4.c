/* The renderer: four-component dot products in VU0. */
#include "common.h"

#define EMIT(v, flag)       \
    p = (f32 *)(v);         \
    p++;                    \
    *(u32 *)out = flag;     \
    out++;                  \
    *out++ = *p++;          \
    *out++ = *p++;          \
    *out++ = *p++;          \
    *out++ = du + *p++;     \
    *out++ = red * *p++;    \
    *out++ = green * *p++;  \
    *out++ = blue * *p

typedef struct {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 r;
    f32 g;
    f32 b;
    f32 cx;
    f32 cy;
    u8 unk28[0x18];
} Vertex;

extern s32 gsMemFreeUnits;
extern void sysPrefetch();
extern f32 *thStripEmitClipped(Vertex *, Vertex *, Vertex *, f32 *, f32, f32, f32, f32);

s32 gsMemGetFree(void) {
    return gsMemFreeUnits;
}

f32 *thStripEmitCulled(s16 *list, Vertex *verts, s32 count, f32 *out, f32 du, f32 red, f32 green, f32 blue) {
    f32 *p;
    do {
        Vertex *a;
        Vertex *b;
        Vertex *c;
        f32 sign;
        s32 open;
        s32 n;
        n = *(list++);
        sign = 1.0f;
        a = &verts[*(list++)];
        sysPrefetch(a);
        if (n < 0) {
            sign = -sign;
            n = -n;
        }
        b = &verts[*(list++)];
        n -= 2;
        open = 0;
        sysPrefetch(b);
        do {
            f32 area;
            s32 clip;
            c = &verts[*(list++)];
            sysPrefetch(c);
            clip = 0;
            if (((a->w <= 1.0f) || (b->w <= 1.0f)) || (c->w <= 1.0f)) {
                area = 1.0f;
                clip = 1;
            } else {
                area = (((b->x - a->x) * (c->y - b->y)) - ((b->y - a->y) * (c->x - b->x))) * sign;
            }
            if (area < 0.0f) {
                if (open == 0) {
                    open = 1;
                    EMIT(a, 0xE0000000);
                }
                open++;
                EMIT(b, 0xE0000000);
            } else {
                if (open != 0) {
                    open = 0;
                    EMIT(b, 0xF0000000);
                }
                if (clip != 0) {
                    if (((a->w > 1.0f) || (b->w > 1.0f)) || (c->w > 1.0f)) {
                        if (((((c->cx * ((b->w * a->cy) - (b->cy * a->w))) + (c->cy * ((b->cx * a->w) - (b->w * a->cx)))) + (c->w * ((b->cy * a->cx) - (b->cx * a->cy)))) * sign) < 0.0f) {
                            out = thStripEmitClipped(a, b, c, out, du, red, green, blue);
                        }
                    }
                }
            }
            a = b;
            sign = -sign;
            b = c;
            sysPrefetch(list + 1);
        }
        while ((--n) != 0);
        if (open != 0) {
            EMIT(c, 0xF0000000);
        }
    }
    while (--count != 0);
    return out;
}

void thVec4DotToW(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg1) + 0xC) = (f32) ((*(f32 *)((u8 *)(arg0) + 0) * *(f32 *)((u8 *)(arg1) + 0)) + (*(f32 *)((u8 *)(arg0) + 4) * *(f32 *)((u8 *)(arg1) + 4)) + (*(f32 *)((u8 *)(arg0) + 8) * *(f32 *)((u8 *)(arg1) + 8)) + (*(f32 *)((u8 *)(arg0) + 0xC) * *(f32 *)((u8 *)(arg1) + 0xC)));
}

void thVec4LengthSqToW(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;

    temp_f0 = *(f32 *)((u8 *)(arg0) + 0);
    temp_f3 = *(f32 *)((u8 *)(arg0) + 4);
    temp_f2 = *(f32 *)((u8 *)(arg0) + 8);
    temp_f1 = *(f32 *)((u8 *)(arg0) + 0xC);
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) ((temp_f0 * temp_f0) + (temp_f3 * temp_f3) + (temp_f2 * temp_f2) + (temp_f1 * temp_f1));
}

void thVec4LengthSqToWCopy(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;

    temp_f0 = *(f32 *)((u8 *)(arg0) + 0);
    temp_f3 = *(f32 *)((u8 *)(arg0) + 4);
    temp_f2 = *(f32 *)((u8 *)(arg0) + 8);
    temp_f1 = *(f32 *)((u8 *)(arg0) + 0xC);
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) ((temp_f0 * temp_f0) + (temp_f3 * temp_f3) + (temp_f2 * temp_f2) + (temp_f1 * temp_f1));
}

void thVec4DotToWCopy(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg1) + 0xC) = (f32) ((*(f32 *)((u8 *)(arg0) + 0) * *(f32 *)((u8 *)(arg1) + 0)) + (*(f32 *)((u8 *)(arg0) + 4) * *(f32 *)((u8 *)(arg1) + 4)) + (*(f32 *)((u8 *)(arg0) + 8) * *(f32 *)((u8 *)(arg1) + 8)) + (*(f32 *)((u8 *)(arg0) + 0xC) * *(f32 *)((u8 *)(arg1) + 0xC)));
}
