/* score 100 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} S232BD8Vec;
typedef struct  {
    S232BD8Vec *verts;
    s32 *colors;
    s32 unk8;
    s32 type;
} S232BD8;
extern s32 *gFieldWorkBuffer;

void DbgDrawTriangle(S232BD8Vec *a, S232BD8Vec *b, S232BD8Vec *c, s32 color) {
    S232BD8 prim;
    s32 *colors = gFieldWorkBuffer;
    f32 new_var;
    S232BD8Vec *verts = (S232BD8Vec *) (colors + 4);
    prim.verts = (S232BD8Vec *) (colors + 4);
    prim.colors = colors;
    colors[0] = color;
    colors[1] = color;
    colors[2] = color;
    colors[3] = color;
    ((S232BD8Vec *) (colors + 4))[0].x = a->x;
    ((S232BD8Vec *) (colors + 4))[0].y = a->y;
    prim.type = 4;
    ((S232BD8Vec *) (colors + 4))[0].z = (new_var = a->z);
    ((S232BD8Vec *) (colors + 4))[1].x = b->x;
    new_var = b->y;
    ((S232BD8Vec *) (colors + 4))[1].y = new_var;
    ((S232BD8Vec *) (colors + 4))[1].z = b->z;
    ((S232BD8Vec *) (colors + 4))[2].x = c->x;
    ((S232BD8Vec *) (colors + 4))[2].y = c->y;
    ((S232BD8Vec *) (colors + 4))[2].z = c->z;
    ((S232BD8Vec *) (colors + 4))[3].x = a->x;
    ((S232BD8Vec *) (colors + 4))[3].y = a->y;
    ((S232BD8Vec *) (colors + 4))[3].z = a->z;
    ((void (*)(S232BD8 *, s32, s32)) (*((s32 *) 0x1005D8)))(&prim, 3, 2);
}
