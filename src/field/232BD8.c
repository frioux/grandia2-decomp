#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S232BD8Vec;

typedef struct {
    S232BD8Vec *verts;
    s32 *colors;
    s32 unk8;
    s32 type;
} S232BD8;

extern s32 *gFieldWorkBuffer;
typedef union {
    s32 i;
    f32 f;
} S232BD8Color;

void func_00232BD8(S232BD8Vec *a, S232BD8Vec *b, s32 color) {
    S232BD8 prim;
    s32 *colors = gFieldWorkBuffer;
    S232BD8Vec *verts = (S232BD8Vec *)(colors + 0x10);

    prim.colors = colors;
    prim.verts = verts;
    verts[0].x = a->x;
    prim.unk8 = 0;
    verts[0].y = a->y;
    verts[0].z = a->z;
    ((S232BD8Color *) colors)[0].i = color;
    verts[1].x = b->x;
    verts[1].y = b->y;
    verts[1].z = b->z;
    ((S232BD8Color *) colors)[1].i = color;
    prim.type = 2;
    (*(void (**)(S232BD8 *, s32, s32))njDrawLine3DSlot)(&prim, 1, 0);
}
