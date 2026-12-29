#include "common.h"

extern s32 njCnkShapeInterpolate(s32, s32, s32);
extern s32 njCnkShapeMotion;

s32 njCnkShapeGetVertex(s32 arg0, s32 arg1, s32 arg2) {
    s32 result = 0;
    volatile u8 unused; /* the frame on the disc has room for one more */

    if (njCnkShapeMotion == 0) {
        return 0;
    }
    if (arg0 != 0) {
        result = njCnkShapeInterpolate(0x10, arg0, arg2);
    }
    if (arg1 != 0) {
        result |= njCnkShapeInterpolate(0x20, arg1, arg2) * 2;
    }
    return result;
}

typedef struct {
    f32 unk0[3];
    f32 x;
    f32 unk10[3];
    f32 y;
    f32 unk20[4];
} Vertex;

/* Bring the texture coordinates of the corner before `v` near those of `v`. */
s32 njCnkWrapTexCoord(Vertex *v) {
    f32 dx = (v - 1)->x - v->x;
    f32 dy = (v - 1)->y - v->y;

    if (dx >= 3.0f || dx <= -3.0f || dy >= 3.0f || dy <= -3.0f) {
        if (dx >= 3.0f) {
            while (dx >= 3.0f) {
                (v - 1)->x -= 5.12f;
                dx = (v - 1)->x - v->x;
            }
        } else if (dx <= -3.0f) {
            while (dx <= -3.0f) {
                (v - 1)->x += 5.12f;
                dx = (v - 1)->x - v->x;
            }
        }
        if (dy >= 3.0f) {
            while (dy >= 3.0f) {
                (v - 1)->y -= 5.12f;
                dy = (v - 1)->y - v->y;
            }
        } else if (dy <= -3.0f) {
            while (dy <= -3.0f) {
                (v - 1)->y += 5.12f;
                dy = (v - 1)->y - v->y;
            }
        }
        return 1;
    }
    return 0;
}
