#include "common.h"
#include "ninja.h"
#include "slots.h"

extern s32 *gFieldWorkBuffer;
extern void MtxSinCos(s32, f32 *, f32 *);

/* a circle of eight lines in the ground plane */
void func_00232C68(NJS_VECTOR *center, u32 color, f32 radius) {
    NJS_POINT3COL line;
    f32 s;
    f32 c;
    s32 *work = gFieldWorkBuffer;
    NJS_COLOR *colors = (NJS_COLOR *) work;
    NJS_VECTOR *points = (NJS_VECTOR *) (work + 16);
    s32 i;
    s32 step = 0x10000 / 8;

    line.p = points;
    line.col = colors;
    line.tex = NULL;
    for (i = 0; i < 9; i++) {
        MtxSinCos(i * step, &s, &c);
        points[i].x = center->x + c * radius;
        points[i].y = center->y;
        points[i].z = center->z + s * radius;
        colors[i].color = color;
    }
    line.num = 9;
    ((void (*)(NJS_POINT3COL *, s32, u32)) *(s32 *) njDrawLine3DSlot)(&line, 8, 2);
}
