/* score 870 - same size, register allocation and instruction order differ */
#include "common.h"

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

extern s32 *D_0023A3D4;

void func_00232F68(S232BD8Vec *a, S232BD8Vec *b, S232BD8Vec *c, s32 color) {
    S232BD8 prim;
    s32 *colors = D_0023A3D4;
    S232BD8Vec *verts = (S232BD8Vec *)(colors + 4);

//P
    prim.verts = verts;
    prim.colors = colors;
    prim.unk8 = 0;
    prim.type = 4;
//E
//{
    colors[0] = colors[1] = colors[2] = colors[3] = color;
//|
    colors[3] = color;
    colors[0] = color;
    colors[1] = color;
    colors[2] = color;
//}
    verts[0].x = a->x;
    verts[0].y = a->y;
    verts[0].z = a->z;
    verts[1].x = b->x;
    verts[1].y = b->y;
    verts[1].z = b->z;
    verts[2].x = c->x;
    verts[2].y = c->y;
    verts[2].z = c->z;
    verts[3].x = a->x;
    verts[3].y = a->y;
    verts[3].z = a->z;
    (*(void (**)(S232BD8 *, s32, s32))0x1005D8)(&prim, 3, 2);
}
